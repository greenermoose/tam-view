#include "core.h"
#include "interface.h"

#include <tam_key.h>
#include <tam_proc.h>
#include <tam_tty.h>
#include <tam_uni.h>

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef WATCH_INTERVAL_MS // the test build looks more often
#define WATCH_INTERVAL_MS 250
#endif
#define WHEEL_MARGIN 3

/* The viewer as text in a terminal. */
struct pager {
    struct view v;
    tam_tty_t tty;
    tam_tui_t *ui;
    tam_tui_actions_t *actions;
    unsigned char input[TAM_KEY_BUF_SIZE];
    size_t input_used, input_length;
    tam_tui_list_t mouse_rows;
    bool draw_overlay;
    bool overlay_shown;
    char *text;     // the styled rows of v.next
    size_t stride;
    int result;
    // paint() collects a whole frame here and writes it at once, inside
    // synchronized output, so the terminal never shows half a frame.
    char *frame;
    size_t frame_length;
    size_t frame_capacity;
    bool batching;
};

// Only the signal handler writes these flags and the wakeup byte.
static volatile sig_atomic_t wake_fd = -1;
static volatile sig_atomic_t interrupted;
static volatile sig_atomic_t resized;
static volatile sig_atomic_t suspended;

static void on_signal(int sig)
{
    int error = errno;
    if (sig == SIGWINCH)
        resized = 1;
    else if (sig == SIGTSTP)
        suspended = 1;
    else
        interrupted = sig;
    if (wake_fd >= 0) {
        unsigned char byte = 0;
        (void)write((int)wake_fd, &byte, 1);
    }
    errno = error;
}

static int signal_pipe(int fd[2])
{
    if (pipe(fd) < 0)
        return -1;
    for (int i = 0; i < 2; i++) {
        if (fcntl(fd[i], F_SETFL, O_NONBLOCK) < 0 ||
            fcntl(fd[i], F_SETFD, FD_CLOEXEC) < 0)
            return -1;
    }
    wake_fd = fd[1];
    struct sigaction action = {.sa_handler = on_signal};
    sigemptyset(&action.sa_mask);
    const int signals[] = {SIGWINCH, SIGTSTP, SIGINT, SIGTERM, SIGHUP, SIGQUIT};
    for (size_t i = 0; i < sizeof(signals) / sizeof(signals[0]); i++) {
        if (sigaction(signals[i], &action, NULL) < 0)
            return -1;
    }
    return 0;
}

static int write_frame(struct pager *p, const char *text, size_t length)
{
    if (!p->batching)
        return tam_tty_write(&p->tty, text, length);
    if (length > p->frame_capacity - p->frame_length) {
        size_t capacity = p->frame_capacity ? p->frame_capacity : 4096;
        while (length > capacity - p->frame_length) {
            if (capacity > SIZE_MAX / 2) {
                errno = ENOMEM;
                return -1;
            }
            capacity *= 2;
        }
        char *frame = realloc(p->frame, capacity);
        if (!frame)
            return -1;
        p->frame = frame;
        p->frame_capacity = capacity;
    }
    memcpy(p->frame + p->frame_length, text, length);
    p->frame_length += length;
    return 0;
}

static int output(struct pager *p, const char *text)
{
    return write_frame(p, text, strlen(text));
}

static int ui_output(void *ctx, const char *text, size_t length)
{
    struct pager *p = ctx;
    return p->draw_overlay ? write_frame(p, text, length) : 0;
}

static int cursor_move(struct pager *p, int n, char direction)
{
    if (!n)
        return 0;
    char sequence[32];
    snprintf(sequence, sizeof(sequence), "\033[%d%c", n, direction);
    return output(p, sequence);
}

static int size_view(struct pager *p)
{
    int rows, cols;
    tam_tty_size(&p->tty, &rows, &cols);
    int height = rows > 1 ? rows - 1 : 1;
    p->v.height = height < MAX_ROWS ? height : MAX_ROWS;
    p->v.width = cols < MAX_COLUMNS ? cols : MAX_COLUMNS;
    if (p->ui && tam_tui_resize(p->ui, p->v.height + (rows > 1),
                                p->v.width) < 0)
        return -1;
    size_t stride = tam_render_row_styled_capacity(p->v.width);
    char *text = realloc(p->text, (size_t)p->v.height * stride);
    if (!text)
        return -1;
    p->text = text;
    p->stride = stride;
    return 0;
}

static bool active_osc8(const struct pager *p)
{
    if (p->v.opts.hyperlinks_mode == VIEW_HYPERLINKS_ALWAYS)
        return true;
    if (p->v.opts.hyperlinks_mode == VIEW_HYPERLINKS_NEVER)
        return false;
    return p->v.opts.hyperlinks && p->v.opts.color;
}


static int build_page(struct pager *p, struct tam_position *end)
{
    struct page *f = &p->v.next;
    f->count = 0;
    f->valid = true;
    *end = p->v.top;

    struct file_entry *cur = &p->v.files[p->v.file_index];
    const struct tam_render_styles *doc_st =
        (p->v.opts.color && cur->render_mode && cur->has_rendered)
        ? &cur->rendered_styles : NULL;
    const struct tam_render_links *lk = view_links(&p->v);
    bool attn_mode = view_has_attention(&p->v);
    bool want_osc8 = lk && active_osc8(p);
    bool want_search = p->v.opts.color && p->v.search.valid && p->v.search.highlight;
    struct tam_render_styles line_matches = {0};
    off_t cached_ls = -1;
    int rc = TAM_RENDER_ROW;

    for (; f->count < p->v.height; f->count++) {
        struct tam_position row = *end;
        f->rows[f->count] = row;
        if (want_search) {
            off_t ls = view_line_start(p->v.source, row.byte);
            if (ls >= 0 && ls != cached_ls) {
                view_line_matches(&p->v, ls, &line_matches);
                cached_ls = ls;
            }
        }
        bool is_attn = attn_mode && p->v.opts.color && tam_position_equal(row, p->v.attn);
        struct tam_render_row_style rs = {
            .doc_spans = doc_st ? doc_st->spans : NULL,
            .doc_count = doc_st ? doc_st->count : 0,
            .search_spans = want_search ? line_matches.spans : NULL,
            .search_count = want_search ? line_matches.count : 0,
            .links = lk,
            .focused_link = (p->v.opts.color && attn_mode) ? p->v.focused_link : -1,
            .attention = is_attn,
            .linux_vt = p->v.opts.linux_vt,
            .osc8 = want_osc8
        };
        const struct tam_render_row_style *rsp =
            (rs.doc_count > 0 || rs.search_count > 0 || rs.attention ||
             (rs.links && (rs.focused_link >= 0 || rs.osc8))) ? &rs : NULL;
        int result = tam_render_row_styled(p->v.source, row, p->v.width,
                                     p->v.h_offset, p->v.chop, rsp,
                                     p->text + f->count * p->stride, end);
        if (result != TAM_RENDER_ROW) {
            rc = result;
            goto done;
        }
    }
    if (end->tab_left) {
        rc = TAM_RENDER_ROW;
        goto done;
    }
    int b = tam_source_byte(p->v.source, end->byte);
    rc = b < 0 ? b : TAM_RENDER_ROW;

done:
    tam_render_styles_free(&line_matches);
    return rc;
}

static size_t mouse_row_count(void *ctx)
{
    struct pager *p = ctx;
    return (size_t)p->v.height + 2 * WHEEL_MARGIN;
}

static void mouse_row(void *ctx, size_t index, tam_tui_row_t *row)
{
    (void)ctx;
    (void)index;
    (void)row;
}

static tam_tui_status_t status_line(struct pager *p)
{
    const char *hints = NULL;
    if (p->v.status_version) {
        // Keep the document range and version before optional commands.
        int left = tam_uni_str_width(p->v.status_left, strlen(p->v.status_left));
        if (p->v.width - left >= 19)
            hints = tam_tui_hints(p->ui);
    }
    return (tam_tui_status_t){
        .left = p->v.status_left,
        .hints = hints,
        .version = p->v.status_version ? VIEW_VERSION : NULL,
        .name = "tam-view",
    };
}

/* The streaming pager owns the primary-screen rows. The shared interface
 * registers hit targets in the same coordinates and overlays its modals. */
static int draw_ui(struct pager *p, bool overlay)
{
    tam_tui_modal_t modal = tam_tui_modal(p->ui);
    if (overlay && tam_tty_cursor_visible(&p->tty,
            modal == TAM_TUI_MODAL_PROMPT || modal == TAM_TUI_MODAL_MENU) < 0)
        return -1;
    p->draw_overlay = overlay;
    tam_tui_frame_begin(p->ui);
    if (p->tty.mouse_on) {
        tam_tui_rect_t body = {0, 0, p->v.height, p->v.width};
        const tam_tui_list_model_t model = {mouse_row_count, mouse_row, p, NULL, 0};
        p->mouse_rows.top = WHEEL_MARGIN;
        p->mouse_rows.current = WHEEL_MARGIN;
        for (int row = 0; row < p->v.next.count; row++) {
            if (tam_position_equal(p->v.next.rows[row], p->v.attn)) {
                p->mouse_rows.current += (size_t)row;
                break;
            }
        }
        tam_tui_list_draw(p->ui, body, &p->mouse_rows, &model,
                          view_has_attention(&p->v) && p->v.focused_link >= 0);
    }
    const tam_tui_status_t line = status_line(p);
    tam_tui_status(p->ui, &line);
    int rc = tam_tui_frame_end(p->ui);
    p->draw_overlay = false;
    return rc;
}

static int restore_overlay_cursor(struct pager *p)
{
    char position[48];
    if (tam_tty_cursor_visible(&p->tty, true) < 0)
        return -1;
    snprintf(position, sizeof(position), "\033[%d;1H", p->tty.rows);
    return output(p, position);
}

static int paint_frame(struct pager *p)
{
    if (tam_tui_modal(p->ui) != TAM_TUI_MODAL_NONE && p->v.current.valid) {
        p->overlay_shown = true;
        p->v.dirty = false;
        return draw_ui(p, true);
    }
    if (p->overlay_shown) {
        p->overlay_shown = false;
        p->v.redraw = true;
        if (restore_overlay_cursor(p) < 0)
            return -1;
    }
    struct tam_position end;
    int state = build_page(p, &end);
    if (state == TAM_RENDER_ERROR)
        return -1;
    bool at_last_file = p->v.file_index >= p->v.cli_file_count ||
                        p->v.file_index + 1 >= p->v.cli_file_count;
    bool eof_doc = state == TAM_RENDER_EOF;
    bool final = p->v.opts.quit_at_eof && eof_doc && !p->v.following &&
                 !p->v.hold_eof && at_last_file;
    struct file_entry *file = &p->v.files[p->v.file_index];
    if (!tam_position_equal(file->page_top, p->v.top))
        file->page_top_valid = false;
    if (eof_doc && !p->v.keep_top && !file->page_top_valid &&
        p->v.next.count < p->v.height && (p->v.top.byte || p->v.top.tab_left)) {
        if (p->v.next.count == 0 && p->v.top.byte > 0) {
            off_t size = tam_source_size(p->v.source);
            if (size < 0)
                return -1;
            if (end.byte > size)
                end = (struct tam_position){.byte = size};
        }
        if (view_back(&p->v, end, p->v.height, &p->v.top) < 0 ||
            build_page(p, &end) == TAM_RENDER_ERROR)
            return -1;
    }

    if (view_has_attention(&p->v) && p->v.next.count > 0) {
        bool in_view = false;
        for (int i = 0; i < p->v.next.count; i++) {
            if (tam_position_equal(p->v.next.rows[i], p->v.attn)) {
                in_view = true;
                break;
            }
        }
        if (!in_view) {
            if (tam_position_compare(p->v.attn, p->v.next.rows[0]) < 0)
                p->v.attn = p->v.next.rows[0];
            else
                p->v.attn = p->v.next.rows[p->v.next.count - 1];
            view_catch_link(&p->v, 1);
            if (build_page(p, &end) == TAM_RENDER_ERROR)
                return -1;
        }
    }

    struct page *old = &p->v.current;
    struct page *f = &p->v.next;
    bool empty_wait = f->count == 0 && state == TAM_RENDER_WAIT &&
                      !old->valid && p->v.prompt == PROMPT_NONE && !p->v.message &&
                      !p->v.following && tam_tui_modal(p->ui) == TAM_TUI_MODAL_NONE;
    if (empty_wait) {
        p->v.dirty = false;
        p->v.scroll = false;
        p->v.redraw = false;
        p->v.keep_top = false;
        p->v.waiting = true;
        return 0;
    }

    int body_rows = p->tty.rows - 1;
    bool compact = f->count == 0 && (!old->valid || old->compact);
    bool single_row = !compact && body_rows == 0 && f->count > 0;
    if (tam_tty_mouse(&p->tty, !compact && !final && !p->v.opts.linux_vt &&
                      !tam_tui_too_small(p->ui)) < 0)
        return -1;
    if (compact) {
        if ((!final || old->valid) && output(p, "\r\033[K") < 0)
            return -1;
    } else {
        int first = 0;
        bool scrolling = !p->v.redraw && old->valid && !old->compact &&
                         body_rows > 0 && old->count == body_rows && f->count > 0 &&
                         (tam_position_equal(f->rows[0], old->rows[0]) ||
                          (p->v.scroll && tam_position_compare(f->rows[0], old->rows[0]) > 0));
        if (scrolling) {
            for (int i = 0; i < old->count; i++) {
                if (tam_position_equal(old->rows[i], f->rows[0])) {
                    first = old->count - i;
                    break;
                }
            }
            if (first > f->count)
                scrolling = false;
        }
        if (!scrolling) {
            first = 0;
            if (old->valid && !old->compact && cursor_move(p, body_rows, 'A') < 0)
                return -1;
        }

        for (int i = first; i < f->count; i++) {
            if (output(p, "\r\033[K") < 0 ||
                output(p, p->text + i * p->stride) < 0 ||
                (!single_row && output(p, "\r\n") < 0))
                return -1;
        }
        for (int i = f->count; i < body_rows; i++) {
            if (output(p, "\r\033[K\r\n") < 0)
                return -1;
        }
        if (!single_row && output(p, "\r\033[K") < 0)
            return -1;
    }

    if (!single_row && !final && !p->v.quit) {
        char line[MAX_COLUMNS * 4 + 1];
        const char *message = p->v.message;
        if (eof_doc && !p->v.following && !message && !view_has_attention(&p->v) &&
            !p->v.files[p->v.file_index].watch_unavailable)
            p->v.message = at_last_file ? "End of file (q quit)"
                                      : "End of file (:n next, q quit)";
        view_status(&p->v, state);
        p->v.message = message;
        const tam_tui_status_t bar = status_line(p);
        if (!p->v.status_version) {
            tam_render_label(line, sizeof(line), p->v.width, p->v.status_left);
        } else if (!tam_tui_status_format(line, sizeof(line), p->v.width, &bar,
                      p->v.opts.ascii ? TAM_TUI_CHARS_ASCII : TAM_TUI_CHARS_AUTO)) {
            line[0] = '\0';
        }
        if (output(p, line) < 0 ||
            (tam_tui_modal(p->ui) == TAM_TUI_MODAL_NONE && draw_ui(p, false) < 0))
            return -1;
    }
    memcpy(old->rows, f->rows, (size_t)f->count * sizeof(f->rows[0]));
    old->count = f->count;
    old->valid = true;
    old->at_eof = eof_doc;
    old->compact = compact;
    if (view_watching(&p->v))
        view_capture(&p->v);

    p->v.dirty = false;
    p->v.scroll = false;
    p->v.redraw = false;
    p->v.keep_top = false;
    p->v.waiting = state == TAM_RENDER_WAIT;
    if (!final && tam_tui_modal(p->ui) != TAM_TUI_MODAL_NONE) {
        p->overlay_shown = true;
        return draw_ui(p, true);
    }
    if (final) {
        if (single_row && output(p, "\r\n") < 0)
            return -1;
        old->valid = false; // The prompt line is already clear.
        old->compact = false;
        p->v.quit = true;
    }
    return 0;
}

static int paint(struct pager *p)
{
    p->frame_length = 0;
    p->batching = true;
    int result = paint_frame(p);
    p->batching = false;
    if (result < 0 || p->frame_length == 0)
        return result;
    if (tam_tty_frame_begin(&p->tty) < 0 ||
        tam_tty_write(&p->tty, p->frame, p->frame_length) < 0 ||
        tam_tty_frame_end(&p->tty) < 0)
        return -1;
    return 0;
}

static int keep_output_processing(const tam_tty_t *tty);

/* Read the line of text that a key asked for. */
static int prompt_line(struct pager *p)
{
    const tam_tui_prompt_options_t options = {.label = p->v.ask_label,
                                              .submit = p->v.ask_submit};
    p->v.ask_label = NULL;
    return tam_tui_prompt(p->ui, &options);
}

static int open_file(struct pager *p, const char *path)
{
    if (!*path)
        return 0;

    static const char *const env[] = {"TAM_OPEN_HOLD=1", NULL};
    const tam_proc_opts_t options = {.stdin_fd = p->tty.in_fd, .env = env};
    const char *const argv[] = {"tam-open", "--", path, NULL};
    int status = 0;
    int error = 0;
    if (output(p, "\033[?25h\r\033[K") < 0 || tam_tty_suspend(&p->tty) < 0)
        return -1;
    if (tam_run_foreground_opts(argv, &options, &status) < 0)
        error = errno;
    if (tam_tty_resume(&p->tty) < 0 || keep_output_processing(&p->tty) < 0)
        return -1;
    p->v.current.valid = false;
    p->overlay_shown = false;
    p->v.keep_top = true;
    p->input_used = p->input_length;

    if (error == ENOENT) {
        p->v.message = "Cannot open file: tam-open is not installed";
    } else if (error != 0) {
        snprintf(p->v.message_buf, sizeof(p->v.message_buf), "Cannot start tam-open: %s",
                 strerror(error));
        p->v.message = p->v.message_buf;
    } else if (status != 0) {
        snprintf(p->v.message_buf, sizeof(p->v.message_buf),
                 "tam-open could not open the file (status %d)", status);
        p->v.message = p->v.message_buf;
    } else {
        p->v.message = NULL;
    }
    return 0;
}

static int submit_prompt(struct pager *p, const char *text)
{
    if (p->v.prompt == PROMPT_OPEN_FILE) {
        p->v.prompt = PROMPT_NONE;
        return p->v.no_file ? view_open_first(&p->v, text) : open_file(p, text);
    }
    return view_ask_text(&p->v, text);
}

static int copy_line(struct pager *p)
{
    const char *line;
    size_t length;
    if (!view_current_line(&p->v, &line, &length))
        return 0;
    if (tam_tty_osc52_copy(&p->tty, line, length) < 0) {
        p->v.message = "Cannot copy the current line";
    } else {
        p->v.message = "Copied current line";
    }
    return 0;
}

static int refresh_size(struct pager *p)
{
    if (p->overlay_shown && restore_overlay_cursor(p) < 0)
        return -1;
    if (p->v.current.valid &&
        output(p, p->v.current.compact ? "\r\033[K" : "\r\033[K\r\n") < 0)
        return -1;
    p->v.current.valid = false;
    p->v.current.compact = false;
    p->v.dirty = true;
    if (p->v.job == JOB_ADVANCE || p->v.job == JOB_PAGE_FORWARD)
        p->v.job = JOB_IDLE;
    if (size_view(p) < 0)
        return -1;
    return view_resized(&p->v);
}

static int keep_output_processing(const tam_tty_t *tty)
{
    if (!tty->interactive || !tty->saved_termios)
        return 0;
    struct termios tio;
    if (tcgetattr(tty->in_fd, &tio) < 0)
        return -1;
    tio.c_oflag = tty->saved.c_oflag;
    return tcsetattr(tty->in_fd, TCSADRAIN, &tio);
}

static int suspend_view(struct pager *p)
{
    if (p->overlay_shown && restore_overlay_cursor(p) < 0)
        return -1;
    if (p->v.current.valid && output(p, "\r\033[K") < 0)
        return -1;
    /* Pause, then come back with exactly the modes we had. job_stop also
     * pauses a session leader, whose SIGTSTP the kernel would discard. */
    if (tam_tty_job_stop(&p->tty) < 0)
        return -1;
    if (interrupted)
        return 0;
    if (keep_output_processing(&p->tty) < 0)
        return -1;
    p->input_used = p->input_length;
    return refresh_size(p);
}

static int poll_keys(struct pager *p)
{
    ssize_t count = read(p->tty.in_fd, p->input, sizeof(p->input));
    if (count < 0)
        return errno == EINTR ? 0 : -1;
    if (count == 0)
        p->v.quit = true;
    p->input_length = (size_t)count;
    p->input_used = 0;
    return 0;
}

static int next_event(struct pager *p, tam_tui_event_t *event)
{
    for (;;) {
        int ready = tam_tui_next(p->ui, event);
        if (ready != 0 || p->input_used == p->input_length)
            return ready;
        int taken = tam_tui_feed(p->ui, p->input + p->input_used,
                                 p->input_length - p->input_used);
        if (taken <= 0) {
            if (taken == 0) errno = EIO;
            return -1;
        }
        p->input_used += (size_t)taken;
    }
}

static int point(struct pager *p, const tam_tui_event_t *event)
{
    if (event->type == TAM_TUI_EVENT_SCROLL) {
        if (p->v.following || p->v.job != JOB_IDLE)
            return 0;
        int delta = (int)p->mouse_rows.top - WHEEL_MARGIN;
        if (delta < 0)
            return view_back(&p->v, p->v.top, -delta, &p->v.top);
        if (delta > 0) {
            p->v.cursor = p->v.top;
            p->v.remaining = (unsigned)delta;
            p->v.job = JOB_ADVANCE;
        }
    } else if (event->type == TAM_TUI_EVENT_FOCUS &&
               event->index >= WHEEL_MARGIN &&
               event->index - WHEEL_MARGIN < (size_t)p->v.current.count &&
               view_has_attention(&p->v)) {
        p->v.attn = p->v.current.rows[event->index - WHEEL_MARGIN];
        view_catch_link(&p->v, 1);
    } else if (event->type == TAM_TUI_EVENT_ACTION) {
        return view_follow_link(&p->v);
    }
    return 0;
}

static void reload_keys(struct pager *p)
{
    if (tam_tui_actions_reload(p->actions, p->v.message_buf,
                               sizeof(p->v.message_buf)) == 0) {
        p->v.message = "Keys reloaded";
    } else {
        p->v.message = p->v.message_buf[0] ? p->v.message_buf : "Could not reload keys";
    }
    p->v.dirty = true;
}

static int handle_event(struct pager *p, const tam_tui_event_t *event)
{
    p->v.dirty = true;
    if (event->target == &p->mouse_rows)
        return point(p, event);
    if (event->type == TAM_TUI_EVENT_SUBMIT)
        return submit_prompt(p, event->text);
    if (event->type == TAM_TUI_EVENT_CANCEL) {
        if (tam_tui_modal(p->ui) == TAM_TUI_MODAL_NONE &&
            (p->v.prompt == PROMPT_FIND_FORWARD || p->v.prompt == PROMPT_FIND_BACKWARD ||
             p->v.prompt == PROMPT_GO_TO_LINE || p->v.prompt == PROMPT_OPEN_FILE))
            p->v.prompt = PROMPT_NONE;
        return 0;
    }
    if (event->type == TAM_TUI_EVENT_ACTION && p->v.prompt == PROMPT_NONE) {
        const char *id = event->action;
        if (!strcmp(id, "guidance"))
            return tam_tui_help(p->ui);
        if (!strcmp(id, "execute"))
            return tam_tui_menu(p->ui, true);
        if (!strcmp(id, "reload-keys")) {
            reload_keys(p);
            return 0;
        }
        if (!strcmp(id, "open"))
            return view_ask(&p->v, PROMPT_OPEN_FILE, "Open file", "Open");
        if (!strcmp(id, "go-to-line"))
            return view_ask(&p->v, PROMPT_GO_TO_LINE, "Line number", "Go");
        if (!strcmp(id, "copy"))
            return copy_line(p);
    }
    tam_key_event_t key = {0};
    if (event->type == TAM_TUI_EVENT_TEXT && p->v.prompt == PROMPT_NONE &&
        (event->codepoint < '0' || event->codepoint > '9'))
        return 0;
    if (!view_action_key(event, &key))
        return 0;
    if (p->v.prompt != PROMPT_NONE) {
        /* The mark and file shortcuts take one literal character, even
         * when that character has a binding in the pager. */
        key = event->key;
        if (event->type == TAM_TUI_EVENT_ACTION &&
            !strcmp(event->action, "guidance") && key.mods == TAM_MOD_CTRL)
            return tam_tui_help(p->ui);
        if (key.type == TAM_KEY_CHAR && key.mods == TAM_MOD_CTRL) {
            if (key.codepoint == 'c')
                return copy_line(p);
            if (key.codepoint == 'q') {
                p->v.quit = true;
                return 0;
            }
        }
    }
    return view_key(&p->v, key);
}

static int dispatch(struct pager *p, const tam_tui_event_t *event)
{
    view_key_begin(&p->v);
    int result = handle_event(p, event);
    view_key_done(&p->v);
    if (p->v.pause) {
        p->v.pause = false;
        suspended = 1;
    }
    if (result == 0 && p->v.ask_label)
        result = prompt_line(p);
    return result;
}

static int64_t monotonic_ms(void)
{
    return tam_monotonic_ms();
}

static int run(struct pager *p, int wake, int keys_fd)
{
    int64_t watch_due = 0;
    while (!p->v.quit) {
        if (interrupted) {
            p->result = 128 + interrupted;
            break;
        }
        if (suspended) {
            suspended = 0;
            if (suspend_view(p) < 0)
                return -1;
            continue;
        }
        if (resized) {
            resized = 0;
            if (refresh_size(p) < 0)
                return -1;
        }

        bool watching = view_watching(&p->v);
        if (watching) {
            int64_t now = monotonic_ms();
            if (now < 0)
                return -1;
            if (now >= watch_due) {
                watch_due = now + WATCH_INTERVAL_MS;
                if (view_watch(&p->v, false) < 0)
                    return -1;
            }
        }

        int job_state = TAM_RENDER_ROW;
        if (p->v.job != JOB_IDLE) {
            job_state = view_step(&p->v);
            if (job_state == TAM_RENDER_ERROR)
                return -1;
        }
        if (p->v.dirty && paint(p) < 0)
            return -1;
        if (p->v.quit)
            break;

        tam_tui_event_t event;
        int ready = next_event(p, &event);
        if (ready < 0)
            return -1;
        if (ready > 0) {
            if (dispatch(p, &event) < 0)
                return -1;
            continue;
        }

        struct file_entry *current_file = &p->v.files[p->v.file_index];
        bool pump = view_wants_input(&p->v, job_state == TAM_RENDER_WAIT);
        struct pollfd fds[] = {
            {.fd = wake, .events = POLLIN},
            {.fd = p->tty.in_fd, .events = POLLIN},
            {.fd = pump ? current_file->source.input : -1, .events = POLLIN},
            {.fd = keys_fd, .events = POLLIN},
            {.fd = p->tty.guide_fd, .events = POLLIN}
        };
        bool scanning = p->v.job != JOB_IDLE && job_state != TAM_RENDER_WAIT;
        int timeout = scanning ? 0
                    : tam_tui_waiting(p->ui) ? 50
                    : (p->v.following && !watching && !p->v.source->spool)
                      ? WATCH_INTERVAL_MS : -1;
        bool watch_timeout = false;
        if (watching) {
            int64_t now = monotonic_ms();
            if (now < 0)
                return -1;
            int remaining = now < watch_due ? (int)(watch_due - now) : 0;
            if (timeout < 0 || remaining < timeout) {
                timeout = remaining;
                watch_timeout = true;
            }
        }
        int n = poll(fds, sizeof(fds) / sizeof(fds[0]), timeout);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0)
            return -1;
        if (n == 0 && !scanning && !watch_timeout) {
            if (tam_tui_waiting(p->ui)) {
                int got_event = tam_tui_timeout(p->ui, &event);
                if (got_event < 0 || (got_event > 0 && dispatch(p, &event) < 0))
                    return -1;
            }
            if (p->v.following && !current_file->named && !p->v.source->spool &&
                p->v.job == JOB_IDLE) {
                off_t new_size = 0;
                if (tam_source_refresh(p->v.source, &new_size) == 0 &&
                    new_size != p->v.follow_size) {
                    p->v.follow_size = new_size;
                    p->v.redraw = true;
                    if (new_size < p->v.top.byte)
                        p->v.top = (struct tam_position){0};
                    p->v.job = JOB_GO_END;
                }
            }
        }
        if (fds[0].revents) {
            char bytes[64];
            while (read(wake, bytes, sizeof(bytes)) > 0)
                continue;
            continue;
        }
        if ((fds[4].revents & POLLIN) && tam_tty_guide_take(&p->tty)) {
            tam_tui_feed(p->ui, "\x07", 1);
            p->v.dirty = true;
        }
        if (fds[3].revents & POLLIN) {
            if (tam_tui_keys_signaled(p->actions, keys_fd))
                reload_keys(p);
            continue;
        }
        if (fds[1].revents) {
            if (poll_keys(p) < 0)
                return -1;
            continue;
        }
        if (fds[2].revents && view_read_input(&p->v) < 0)
            return -1;
    }

    if (p->overlay_shown) {
        tam_tui_dismiss(p->ui);
        if (paint(p) < 0)
            return -1;
    }
    if (p->v.current.valid) {
        const char *cleanup = p->tty.rows == 1 && p->v.current.count > 0
                            ? "\r\n" : "\r\033[K";
        if (output(p, cleanup) < 0)
            return -1;
    }
    return p->result;
}

static int dump_inputs(struct file_entry *files, size_t count)
{
    int result = tam_render_dump(&files[0].source, 80);
    for (size_t i = 1; result == 0 && i < count; i++) {
        int fd = open(files[i].path, O_RDONLY | O_CLOEXEC | O_NONBLOCK);
        if (fd < 0)
            return -1;
        struct tam_source s;
        if (tam_source_open(&s, fd) < 0) {
            int err = errno;
            close(fd);
            errno = err;
            return -1;
        }
        result = tam_render_dump(&s, 80);
        int err = errno;
        tam_source_close(&s);
        close(fd);
        errno = err;
    }
    return result;
}

int view_interactive(const struct view_input *inputs, size_t count, int tty,
                     struct view_options opts)
{
    struct pager p = {0};
    if (view_open(&p.v, inputs, count, opts) < 0)
        return -1;
    int wake[2] = {-1, -1};
    int keys_fd = -1;
    int result = -1;
    if (tam_tty_open(&p.tty, tty, STDOUT_FILENO) < 0 ||
        !p.tty.interactive) {
        result = dump_inputs(p.v.files, count);
        view_close(&p.v);
        return result;
    }

    // Job control belongs to the shell. A background pager must stop before
    // changing the settings on its controlling terminal.
    for (;;) {
        pid_t foreground = tcgetpgrp(tty);
        if (foreground == getpgrp())
            break;
        if (foreground < 0)
            goto cleanup;
        if (raise(SIGTTIN) != 0)
            goto cleanup;
    }

    const tam_tui_options_t ui_options = {
        .rows = p.tty.rows,
        .cols = p.tty.cols,
        .colors = !opts.color ? TAM_TUI_COLORS_NONE :
                  opts.linux_vt ? TAM_TUI_COLORS_8 : TAM_TUI_COLORS_AUTO,
        .chars = opts.ascii ? TAM_TUI_CHARS_ASCII : TAM_TUI_CHARS_AUTO,
        .write = ui_output,
        .ctx = &p,
    };
    p.ui = tam_tui_open(&ui_options);
    tam_tui_guide_context(p.ui, "Reading a document",
        "Scroll to read. Use Find to locate a word.");
    p.actions = view_actions(p.v.message_buf, sizeof(p.v.message_buf));
    if (!p.ui || !p.actions)
        goto cleanup;
    if (p.v.message_buf[0])
        p.v.message = p.v.message_buf;
    tam_tui_use(p.ui, p.actions, VIEW_CONTEXT);

    if (size_view(&p) == 0 && signal_pipe(wake) == 0 &&
        tam_tty_raw(&p.tty, true) == 0 &&
        keep_output_processing(&p.tty) == 0 &&
        (opts.linux_vt || tam_tty_paste(&p.tty, true) == 0)) {
        /* Our signal pipe handles INT, TERM, HUP and QUIT; this covers
         * crashes and an exit that skips the cleanup below. */
        (void)tam_tty_install_restore(&p.tty);
        if (view_start(&p.v) < 0 || (p.v.ask_label && prompt_line(&p) < 0))
            goto cleanup;
        keys_fd = tam_tui_keys_watch(p.actions);
        result = run(&p, wake[0], keys_fd);
        if (result < 0 && p.v.current.valid) {
            int error = errno;
            (void)output(&p, "\r\033[K");
            errno = error;
        }
    }

cleanup:;
    int error = errno;
    if (tam_tty_raw(&p.tty, false) < 0 && result == 0) {
        result = -1;
        error = errno;
    }
    tam_tty_close(&p.tty);
    tam_tui_close(p.ui);
    tam_tui_actions_free(p.actions);
    if (keys_fd >= 0)
        close(keys_fd);
    wake_fd = -1;
    for (int i = 0; i < 2; i++)
        if (wake[i] >= 0)
            close(wake[i]);
    free(p.text);
    free(p.frame);
    view_close(&p.v);
    errno = error;
    return result;
}
