/* The viewer in a window. The core (core.h) decides what every key does;
 * tam-atom's reader lays out the rows and draws them. */
#include "window.h"
#include "interface.h"

#include <tam_proc.h>
#include <tam_time.h>
#include <tam_ui.h>

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define APP_ID "org.tamlinux.View"
#define WIDTH 860
#define HEIGHT 900
/* How long one turn of the loop may work before keys get their turn. */
#define WORK_MS 8
/* A file is read again at most this often, however busy its writer is. It is
 * also how often to look when nothing can tell of a change: the folder cannot
 * be watched, or unnamed input that is not a pipe is followed. */
#define LOOK_MS 250
#define COMMANDS_MAX 64

static void update(struct window *w);

/* ---- The text for the reader ---------------------------------------------- */

static size_t text_read(void *data, off_t at, char *buf, size_t cap)
{
    struct window *w = data;
    struct tam_source *s = w->v.source;
    size_t done = 0;
    while (done < cap && tam_source_byte(s, at + (off_t)done) >= 0) {
        /* The byte's block is in memory now. */
        size_t from = (size_t)(at + (off_t)done - s->block);
        size_t have = s->used - from;
        off_t left = s->spool || s->bounded ? s->size - at - (off_t)done : LONG_MAX;
        have = have < cap - done ? have : cap - done;
        have = (off_t)have < left ? have : (size_t)left;
        memcpy(buf + done, s->data + from, have);
        done += have;
    }
    return done;
}

static off_t text_size(void *data)
{
    struct window *w = data;
    off_t size = tam_source_size(w->v.source);
    return size > 0 ? size : 0;
}

static bool marking(const struct window *w)
{
    return w->v.search.valid && w->v.search.highlight;
}

static void text_marks(void *data, off_t line, struct tam_render_styles *out)
{
    struct window *w = data;
    if (marking(w))
        view_line_matches(&w->v, line, out);
}

/* ---- Rows for the core ---------------------------------------------------- */

/* Long lines of plain text wrap, unless they are cut or moved sideways. */
static void fit_reader(struct window *w)
{
    atom_reader_wrap_set(w->reader, !w->v.chop && w->v.h_offset == 0);
    atom_reader_column_set(w->reader, w->v.h_offset);
}

static void rows_source(void *data)
{
    struct window *w = data;
    struct file_entry *f = &w->v.files[w->v.file_index];
    unsigned count = f->render_mode && f->has_rendered ? f->render_count : 0;
    if (w->shown_file == w->v.file_index + 1 && w->shown_count == count) {
        atom_reader_refresh(w->reader);
        return;
    }
    w->shown_file = w->v.file_index + 1;
    w->shown_count = count;
    w->shown_top = -1;
    w->hover = -1;
    bool plain = count == 0 || f->rendered_format == TAM_RENDER_FORMAT_RAW;
    atom_reader_tables_set(w->reader,
                           w->v.opts.color ? &f->rendered_styles : NULL,
                           &f->rendered_links, plain ? NULL : &f->rendered_blocks);
}

static int rows_next(void *data, struct tam_position row, struct tam_position *next)
{
    struct window *w = data;
    struct tam_source *s = w->v.source;
    int b = tam_source_byte(s, row.byte);
    if (b < 0)
        return b;
    fit_reader(w);
    off_t at;
    if (!atom_reader_next(w->reader, row.byte, &at))
        return TAM_RENDER_EOF;
    /* The rest of the last line may still come. */
    if (!s->eof && at >= tam_source_size(s) && tam_source_byte(s, at - 1) != '\n')
        return TAM_RENDER_WAIT;
    *next = (struct tam_position){.byte = at};
    return TAM_RENDER_ROW;
}

static int rows_back(void *data, struct tam_position end, int rows,
                     struct tam_position *out)
{
    struct window *w = data;
    fit_reader(w);
    *out = (struct tam_position){
        .byte = rows > 0 ? atom_reader_back(w->reader, end.byte, rows)
                         : atom_reader_page_back(w->reader, end.byte)};
    return 0;
}

static int rows_align(void *data, struct tam_position target, struct tam_position *out)
{
    struct window *w = data;
    fit_reader(w);
    *out = (struct tam_position){.byte = atom_reader_align(w->reader, target.byte)};
    return 0;
}

/* ---- Showing -------------------------------------------------------------- */

static void finish(struct window *w, int error)
{
    if (w->over)
        return;
    w->over = true;
    w->error = error;
    atom_quit(error != 0);
}

/* The rows in view, for the core. */
static void take_rows(struct window *w)
{
    struct view *v = &w->v;
    off_t rows[MAX_ROWS];
    bool at_end;
    size_t count = atom_reader_rows(w->reader, rows, MAX_ROWS, &at_end);
    count = count < MAX_ROWS ? count : MAX_ROWS;
    /* The row above it may be in view in part. */
    w->shown_top = count > 0 ? rows[0] : atom_reader_top_get(w->reader);
    v->top = (struct tam_position){.byte = w->shown_top};
    for (size_t i = 0; i < count; i++)
        v->next.rows[i] = (struct tam_position){.byte = rows[i]};
    v->next.count = (int)count;
    v->next.valid = true;
    v->next.at_eof = at_end && v->source->eof;
    v->height = count > 0 ? (int)count : 1;
    v->waiting = at_end && !v->source->eof;
}

/* The attention line stays on the screen. */
static void keep_attention(struct view *v)
{
    if (!view_has_attention(v) || v->next.count == 0)
        return;
    for (int i = 0; i < v->next.count; i++)
        if (tam_position_equal(v->next.rows[i], v->attn))
            return;
    v->attn = tam_position_compare(v->attn, v->next.rows[0]) < 0
              ? v->next.rows[0] : v->next.rows[v->next.count - 1];
    view_catch_link(v, 1);
}

static void show_place(struct window *w, char *out, size_t cap)
{
    struct view *v = &w->v;
    struct view_place at;
    view_where(v, &at);
    if (at.known) {
        size_t line = view_has_attention(v) ? at.line : at.top;
        snprintf(out, cap, "Line %zu of %zu", line, at.total);
        return;
    }
    off_t size = text_size(w);
    if (v->next.at_eof)
        snprintf(out, cap, "End");
    else
        snprintf(out, cap, "%d%%",
                 size > 0 ? (int)((double)v->top.byte / (double)size * 100) : 0);
}

static void show_status(struct window *w)
{
    struct view *v = &w->v;
    const struct tam_render_links *links = view_links(v);
    const char *text = view_notice(v, v->waiting ? TAM_RENDER_WAIT : TAM_RENDER_ROW);
    ssize_t link = w->hover >= 0 ? w->hover : v->focused_link;
    char left[SEARCH_SIZE + 80], right[64];
    if (tam_tui_press_waiting(&w->press)) {
        snprintf(left, sizeof(left), "%s", w->press.first);
        text = left;
    } else if (links && link >= 0 && (size_t)link < links->count &&
               (!text || w->hover >= 0)) {
        text = links->items[link].url;
    }
    if (text != left)
        tam_render_label(left, sizeof(left), 400, text ? text : w->hints);
    show_place(w, right, sizeof(right));
    atom_status_set(w->status, left, right);
    if (atom_find_bar_is_open(w->bar) && v->job == JOB_IDLE)
        atom_find_bar_note_set(w->bar, v->message ? left : "");
}

static void show_title(struct window *w)
{
    struct view *v = &w->v;
    char name[SEARCH_SIZE], title[SEARCH_SIZE + 64];
    tam_render_label(name, sizeof(name), 200, v->label);
    if (v->no_file)
        name[0] = '\0';
    else if (v->cli_file_count > 1 && v->file_index < v->cli_file_count) {
        size_t used = strlen(name);
        snprintf(name + used, sizeof(name) - used, " (%zu of %zu)",
                 v->file_index + 1, v->cli_file_count);
    }
    snprintf(title, sizeof(title), "%s%stam-view", name, name[0] ? " - " : "");
    atom_win_title_set(w->win, title);
    atom_win_header_subject_set(w->header, name);
}

/* Put the core's place on the screen. */
static void show(struct window *w)
{
    struct view *v = &w->v;
    fit_reader(w);
    if (marking(w) || w->shown_marks)
        atom_reader_refresh(w->reader);
    w->shown_marks = marking(w);
    if (v->top.byte != w->shown_top)
        atom_reader_top_set(w->reader, v->top.byte);
    take_rows(w);
    keep_attention(v);
    bool attention = view_has_attention(v);
    atom_reader_current_set(w->reader, attention ? v->attn.byte : -1,
                            attention ? v->focused_link : -1);
    v->current = v->next;
    view_capture(v);
    v->dirty = v->scroll = v->redraw = v->keep_top = false;
    if (w->laying_out) {
        v->dirty = true; /* the words around the document come after layout */
        return;
    }
    show_title(w);
    show_status(w);
}

/* ---- Input and changes ---------------------------------------------------- */

static void on_input(int fd, unsigned events, void *data)
{
    (void)fd;
    (void)events;
    struct window *w = data;
    if (view_read_input(&w->v) < 0)
        finish(w, errno);
    update(w);
}

static void read_input(struct window *w, bool job_waits)
{
    struct view *v = &w->v;
    int fd = view_wants_input(v, job_waits) ? v->files[v->file_index].source.input : -1;
    if (fd == w->input_fd)
        return;
    if (w->input_fd >= 0)
        atom_loop_unwatch(atom_main_loop(), w->input_fd);
    w->input_fd = -1;
    if (fd < 0)
        return;
    if (atom_loop_watch(atom_main_loop(), fd, ATOM_FD_READ, on_input, w) < 0)
        finish(w, errno);
    else
        w->input_fd = fd;
}

static void look_again(struct window *w)
{
    w->looked = tam_monotonic_ms();
    if (view_watch(&w->v, false) < 0)
        finish(w, errno);
}

static bool on_later(void *data)
{
    struct window *w = data;
    w->later = 0;
    look_again(w);
    update(w);
    return false;
}

static void on_file(int id, unsigned events, void *data)
{
    (void)id;
    struct window *w = data;
    if (events & (TAM_WATCH_REMOVED | TAM_WATCH_RESCAN))
        w->watched_file = 0; /* its folder may be gone too */
    if (w->later != 0)
        return;
    int64_t wait = w->looked + LOOK_MS - tam_monotonic_ms();
    if (wait > 0) {
        w->later = atom_loop_timer(atom_main_loop(), (uint64_t)wait, on_later, w);
        if (w->later != 0)
            return;
    }
    look_again(w);
    update(w);
}

static bool on_timer(void *data)
{
    struct window *w = data;
    struct view *v = &w->v;
    w->timer = 0;
    if (view_watching(v)) {
        w->watched_file = 0; /* perhaps it can be watched now */
        look_again(w);
    } else if (v->job == JOB_IDLE) {
        v->job = JOB_GO_END;
    }
    update(w);
    return false;
}

/* Watch the file on the screen, also behind a link to it. */
static void watch_file(struct window *w)
{
    struct view *v = &w->v;
    const char *path = v->files[v->file_index].path;
    bool named = view_watching(v);
    if (w->watched_file != v->file_index + 1) {
        for (int i = 0; i < 2; i++) {
            tam_watch_remove(w->watch, w->watch_ids[i]);
            w->watch_ids[i] = 0;
        }
        w->watched_file = v->file_index + 1;
        if (named) {
            char *real = realpath(path, NULL);
            if (real || w->real_file != w->watched_file) {
                free(w->real);
                w->real = real;
                w->real_file = w->watched_file;
            }
            if (!w->watch)
                w->watch = tam_watch_new(atom_main_loop(), 0);
            w->watch_ids[0] = w->watch ? tam_watch_add_file(w->watch, path, on_file, w) : -1;
            if (w->real && w->watch && strcmp(w->real, path) != 0)
                w->watch_ids[1] = tam_watch_add_file(w->watch, w->real, on_file, w);
            /* It may have changed before the watch was there. */
            if (view_watch(v, false) < 0)
                finish(w, errno);
            if (v->dirty && !w->over)
                show(w);
        }
    }
    bool poll = named ? w->watch_ids[0] <= 0
                      : v->following && !v->source->spool;
    if (poll && w->timer == 0) {
        w->timer = atom_loop_timer(atom_main_loop(), LOOK_MS, on_timer, w);
    } else if (!poll && w->timer != 0) {
        atom_loop_timer_cancel(atom_main_loop(), w->timer);
        w->timer = 0;
    }
}

static void work_on(void *data)
{
    update(data);
}

/* Go on with the work at hand, and show what is new. */
static void update(struct window *w)
{
    struct view *v = &w->v;
    int state = TAM_RENDER_ROW;
    int64_t until = tam_monotonic_ms() + WORK_MS;
    while (!w->over && v->job != JOB_IDLE) {
        state = view_step(v);
        if (state == TAM_RENDER_ERROR)
            finish(w, errno);
        if (state != TAM_RENDER_ROW)
            break;
        if (v->job != JOB_IDLE && tam_monotonic_ms() >= until) {
            atom_loop_defer(atom_main_loop(), work_on, w);
            break;
        }
    }
    if (v->quit)
        finish(w, 0);
    if (w->over)
        return;
    if (v->dirty)
        show(w);
    if (w->laying_out)
        return;
    watch_file(w);
    read_input(w, state == TAM_RENDER_WAIT);
}

/* ---- What the user does --------------------------------------------------- */

/* The reader scrolls by itself, and lines wrap elsewhere at another width. */
static void take_place(struct window *w)
{
    struct view *v = &w->v;
    take_rows(w);
    v->current = v->next;
    if (view_has_attention(v))
        rows_align(w, v->attn, &v->attn);
    keep_attention(v);
    v->dirty = true;
}

static void ask(struct window *w)
{
    struct view *v = &w->v;
    const char *label = v->ask_label;
    w->asking = v->prompt;
    v->ask_label = NULL;
    v->prompt = PROMPT_NONE;
    bool find = w->asking == PROMPT_FIND_FORWARD || w->asking == PROMPT_FIND_BACKWARD;
    if (find)
        label = w->asking == PROMPT_FIND_FORWARD ? "Find" : "Find backward";
    atom_find_bar_open(w->bar, label, find ? w->find : "", find);
}

static void open_file(struct window *w, const char *path)
{
    struct view *v = &w->v;
    if (!*path)
        return;
    const char *const argv[] = {"tam-open", "--", path, NULL};
    char name[SEARCH_SIZE];
    tam_render_label(name, sizeof(name), 200, path);
    if (tam_spawn_detached(argv) == 0)
        snprintf(v->message_buf, sizeof(v->message_buf), "Opening %s", name);
    else if (errno == ENOENT)
        snprintf(v->message_buf, sizeof(v->message_buf),
                 "Cannot open file: tam-open is not installed");
    else
        snprintf(v->message_buf, sizeof(v->message_buf), "Cannot start tam-open: %s",
                 strerror(errno));
    v->message = v->message_buf;
}

void window_answer(struct window *w, const char *text)
{
    struct view *v = &w->v;
    take_place(w);
    v->prompt = w->asking;
    if (w->asking == PROMPT_OPEN_FILE) {
        v->prompt = PROMPT_NONE;
        if (!v->no_file)
            open_file(w, text);
        else if (view_open_first(v, text) < 0)
            finish(w, errno);
        else
            show_title(w);
    } else {
        if (w->asking != PROMPT_GO_TO_LINE && *text)
            snprintf(w->find, sizeof(w->find), "%s", text);
        if (view_ask_text(v, text) < 0)
            finish(w, errno);
        if (v->job == JOB_IDLE) {
            update(w);
            return;
        }
    }
    w->asking = PROMPT_NONE;
    atom_find_bar_close(w->bar);
    update(w);
}

static void bar_done(atom_widget *bar, const char *text, void *data)
{
    (void)bar;
    struct window *w = data;
    if (text)
        window_answer(w, text);
    else
        w->asking = PROMPT_NONE;
}

/* The arrows find on, and leave the bar open. */
static void bar_step(atom_widget *bar, bool back, void *data)
{
    struct window *w = data;
    struct view *v = &w->v;
    const char *text = atom_find_bar_text_get(bar);
    take_place(w);
    v->message = NULL;
    if (!v->search.valid || strcmp(text, w->find) != 0) {
        snprintf(w->find, sizeof(w->find), "%s", text);
        v->prompt = back ? PROMPT_FIND_BACKWARD : PROMPT_FIND_FORWARD;
        if (view_ask_text(v, text) < 0)
            finish(w, errno);
    } else {
        bool same = back == (v->search.original_direction < 0);
        const tam_key_event_t key = {.type = TAM_KEY_CHAR, .codepoint = same ? 'n' : 'N'};
        if (view_key(v, key) < 0)
            finish(w, errno);
    }
    update(w);
}

/* The selection, or else the line the reader is at. */
static void copy(struct window *w)
{
    struct view *v = &w->v;
    off_t start, end;
    if (atom_reader_selection_get(w->reader, &start, &end)) {
        v->message = atom_reader_copy(w->reader) == 0 ? "Copied the selection"
                                                      : "Cannot copy the selection";
        return;
    }
    const char *line;
    size_t length;
    if (!view_current_line(v, &line, &length))
        return;
    start = view_line_start(v->source, view_has_attention(v) ? v->attn.byte : v->top.byte);
    atom_reader_selection_set(w->reader, start, start + (off_t)length);
    v->message = length == 0 || atom_reader_copy(w->reader) == 0
                 ? "Copied current line" : "Cannot copy the current line";
    atom_reader_selection_set(w->reader, 0, 0);
}

static void make_hints(struct window *w)
{
    static const char *const ids[] = {"execute", "find", "guidance", "quit"};
    static const char *const names[] = {"Commands", "Find", "Guide", "Quit"};
    w->hints[0] = '\0';
    for (size_t i = 0; i < sizeof(ids) / sizeof(ids[0]); i++) {
        char key[32];
        size_t used = strlen(w->hints);
        if (tam_tui_actions_key(w->actions, VIEW_CONTEXT, ids[i], key, sizeof(key)))
            snprintf(w->hints + used, sizeof(w->hints) - used, "%s%s %s",
                     used ? "   " : "", key, names[i]);
    }
}

static void reload_keys(struct window *w)
{
    struct view *v = &w->v;
    if (tam_tui_actions_reload(w->actions, v->message_buf, sizeof(v->message_buf)) == 0)
        v->message = "Keys reloaded";
    else
        v->message = v->message_buf[0] ? v->message_buf : "Could not reload keys";
    make_hints(w);
    v->dirty = true;
}

static void on_keys_file(int fd, unsigned events, void *data)
{
    (void)events;
    struct window *w = data;
    if (tam_tui_keys_signaled(w->actions, fd)) {
        reload_keys(w);
        atom_guide_refresh(w->reader);
    }
    update(w);
}

static void chosen(atom_widget *owner, const char *id, void *data)
{
    (void)owner;
    window_action(data, id);
}

static bool one_of(const char *id, const char *const *ids)
{
    for (; *ids; ids++)
        if (!strcmp(id, *ids))
            return true;
    return false;
}

/* Every command with its key: the menu and the guide in one. Or only those
 * of the menu that a right click opens. */
static void open_commands(struct window *w, bool all)
{
    static const char *const views[] = {VIEW_CONTEXT, VIEW_WINDOW_CONTEXT, VIEW_CONTEXT};
    static const char *const never[] = {"execute", "guidance", "pause", NULL};
    static const char *const last[] = {"cancel", "reload-keys", "quit", NULL};
    struct atom_command commands[COMMANDS_MAX];
    char keys[COMMANDS_MAX][32];
    size_t count = 0;
    for (size_t i = 0; i < 3; i++) {
        const tam_tui_action_t *list[COMMANDS_MAX];
        size_t n = tam_tui_actions_list(w->actions, views[i], list, COMMANDS_MAX);
        for (size_t k = 0; k < n && count < COMMANDS_MAX; k++) {
            const char *id = list[k]->id;
            if (one_of(id, never) || one_of(id, last) != (i == 2) ||
                (!all && !(list[k]->flags & TAM_TUI_MENU)))
                continue;
            bool bound = tam_tui_actions_key(w->actions, views[i], id, keys[count],
                                             sizeof(keys[count]));
            commands[count] = (struct atom_command){
                id, !strcmp(id, "copy") ? "Copy the selection or line" : list[k]->title,
                bound ? keys[count] : NULL};
            count++;
        }
    }
    if (atom_commands_open(w->reader, commands, count, chosen, w) < 0)
        w->v.message = "Cannot open the commands";
}

static bool zoom(struct window *w, const char *id)
{
    int percent = atom_reader_zoom_get(w->reader);
    if (!strcmp(id, "zoom-in"))
        percent += 10;
    else if (!strcmp(id, "zoom-out"))
        percent -= 10;
    else if (!strcmp(id, "zoom-reset"))
        percent = 100;
    else
        return false;
    atom_reader_zoom_set(w->reader, percent);
    take_place(w);
    snprintf(w->v.message_buf, sizeof(w->v.message_buf), "Text size %d%%",
             atom_reader_zoom_get(w->reader));
    w->v.message = w->v.message_buf;
    return true;
}

static void core_key(struct window *w, tam_key_event_t key)
{
    struct view *v = &w->v;
    bool chop = v->chop, color = v->opts.color;
    if (view_key(v, key) < 0)
        finish(w, errno);
    v->pause = false; /* a window has no shell to go back to */
    if (v->opts.color != color) {
        w->shown_file = 0;
        rows_source(w);
    }
    struct file_entry *f = &v->files[v->file_index];
    if (f->render_mode && f->has_rendered &&
        f->rendered_format != TAM_RENDER_FORMAT_RAW) {
        /* Prose fits the window, so there is nothing at the side. */
        v->h_offset = 0;
        if (v->chop != chop)
            v->message = "Rendered text always wraps (R shows the raw text)";
    }
}

/* id is an action, or NULL for a key without one. */
static void act(struct window *w, const char *id, tam_key_event_t key)
{
    struct view *v = &w->v;
    if (id && !strcmp(id, "guidance")) {
        atom_guide_open(w->reader, &(tam_guide_t){
            .program = "tam-view", .version = VIEW_VERSION,
            .context = "Reading a document",
            .intro = "Scroll to read. Use Find to locate a word, or select text to copy it.",
            .actions = w->actions, .view = VIEW_CONTEXT, .window_view = VIEW_WINDOW_CONTEXT });
        return;
    }
    take_place(w);
    view_key_begin(v);
    if (id && zoom(w, id)) {
        ;
    } else if (id && !strcmp(id, "execute")) {
        open_commands(w, true);
    } else if (id && !strcmp(id, "reload-keys")) {
        reload_keys(w);
    } else if (id && !strcmp(id, "open")) {
        view_ask(v, PROMPT_OPEN_FILE, "Open file", "Open");
    } else if (id && !strcmp(id, "go-to-line")) {
        view_ask(v, PROMPT_GO_TO_LINE, "Line number", "Go");
    } else if (id && !strcmp(id, "copy")) {
        copy(w);
    } else if (id && !strcmp(id, "cancel") && v->job == JOB_IDLE && !v->following &&
               atom_reader_selection_get(w->reader, &(off_t){0}, &(off_t){0})) {
        atom_reader_selection_set(w->reader, 0, 0);
        v->message = NULL;
    } else {
        const tam_tui_event_t event = {
            .type = id ? TAM_TUI_EVENT_ACTION : TAM_TUI_EVENT_TEXT,
            .action = id, .key = key, .codepoint = key.codepoint};
        if (view_action_key(&event, &key))
            core_key(w, key);
    }
    view_key_done(v);
    if (v->ask_label && !w->over)
        ask(w);
    update(w);
}

static void request_guide(void *data)
{
    window_action(data, "guidance");
}

void window_action(struct window *w, const char *id)
{
    act(w, id, (tam_key_event_t){0});
}

bool window_key(void *data, const tam_key_event_t *key)
{
    struct window *w = data;
    struct view *v = &w->v;
    if (w->over)
        return true;
    if (v->prompt != PROMPT_NONE) {
        /* A mark or a file shortcut takes one literal character. */
        const char *id = key->mods & TAM_MOD_CTRL
                         ? tam_tui_actions_lookup(w->actions, VIEW_CONTEXT, key) : NULL;
        if (id && (!strcmp(id, "copy") || !strcmp(id, "quit") || !strcmp(id, "guidance"))) {
            if (strcmp(id, "guidance")) v->prompt = PROMPT_NONE;
            act(w, id, *key);
        } else {
            act(w, NULL, *key);
        }
        return true;
    }
    bool second = tam_tui_press_waiting(&w->press);
    const char *id = tam_tui_actions_press(w->actions, VIEW_CONTEXT, &w->press, key);
    if (!id && !second && !tam_tui_press_waiting(&w->press))
        id = tam_tui_actions_lookup(w->actions, VIEW_WINDOW_CONTEXT, key);
    bool digit = key->type == TAM_KEY_CHAR && !key->mods &&
                 key->codepoint >= '0' && key->codepoint <= '9';
    if (!id && (second || tam_tui_press_waiting(&w->press))) {
        show_status(w);
        return true;
    }
    if (!id && !digit)
        return false;
    act(w, id, *key);
    return true;
}

static void on_click(void *data, off_t row, ssize_t link)
{
    struct window *w = data;
    struct view *v = &w->v;
    if (w->over)
        return;
    take_place(w);
    if (view_has_attention(v)) {
        v->attn = (struct tam_position){.byte = row};
        view_catch_link(v, 1);
    }
    view_key_begin(v);
    if (link >= 0) {
        v->focused_link = link;
        if (view_follow_link(v) < 0)
            finish(w, errno);
    }
    view_key_done(v);
    update(w);
}

static void open_menu(void *data)
{
    struct window *w = data;
    if (w->over)
        return;
    take_place(w);
    open_commands(w, false);
    update(w);
}

static bool on_button(atom_widget *hit, int x, int y, enum atom_pointer_button button,
                      void *data)
{
    struct window *w = data;
    (void)x;
    (void)y;
    if (hit != w->reader || button != ATOM_POINTER_RIGHT)
        return false;
    /* After the press, which still belongs to the document. */
    atom_loop_defer(atom_main_loop(), open_menu, w);
    return true;
}

static void on_hover(void *data, ssize_t link)
{
    struct window *w = data;
    w->hover = link;
    if (!w->laying_out && !w->over)
        show_status(w);
}

static void on_scroll(atom_widget *reader, void *data)
{
    (void)reader;
    struct window *w = data;
    if (w->over)
        return;
    if (w->v.job == JOB_ADVANCE || w->v.job == JOB_PAGE_FORWARD)
        w->v.job = JOB_IDLE;
    take_place(w);
    update(w);
}

/* The window may have another height now, or the bar opened or closed. */
static void after_layout(void *data)
{
    struct window *w = data;
    off_t rows[MAX_ROWS];
    size_t count = atom_reader_rows(w->reader, rows, MAX_ROWS, NULL);
    if (w->over || !w->started ||
        (count == (size_t)w->v.next.count && (count == 0 || rows[0] == w->shown_top)))
        return;
    take_place(w);
    update(w);
}

static void ask_first(void *data)
{
    struct window *w = data;
    if (w->over || !w->v.ask_label)
        return;
    ask(w);
    update(w);
}

static void on_layout(atom_widget *win, int width, void *data)
{
    (void)win;
    (void)width;
    atom_loop_defer(atom_main_loop(), after_layout, data);
}

/* The reader has its first size, or another one. */
static void on_columns(void *data, int columns)
{
    struct window *w = data;
    struct view *v = &w->v;
    v->width = columns < MAX_COLUMNS ? columns : MAX_COLUMNS;
    w->laying_out = true;
    if ((w->started ? view_resized(v) : view_start(v)) < 0)
        finish(w, errno);
    if (v->ask_label) /* the bar opens after this layout */
        atom_loop_defer(atom_main_loop(), ask_first, w);
    w->started = true;
    v->dirty = true;
    if (!w->over)
        show(w);
    w->laying_out = false;
    atom_loop_defer(atom_main_loop(), work_on, w);
}

static void on_close(atom_widget *win, void *data)
{
    (void)win;
    finish(data, 0);
}

/* ---- Opening -------------------------------------------------------------- */

int window_open(struct window *w, atom_widget *win,
                const struct view_input *inputs, size_t count,
                struct view_options opts)
{
    *w = (struct window){.win = win, .keys_fd = -1, .input_fd = -1, .hover = -1};
    if (view_open(&w->v, inputs, count, opts) < 0)
        return -1;
    w->v.height = 1;
    w->v.width = 80;
    w->layout = (struct view_layout){rows_source, rows_next, rows_back, rows_align, w};
    w->v.layout = &w->layout;
    w->actions = view_actions(w->v.message_buf, sizeof(w->v.message_buf));
    if (!w->actions)
        return -1;
    if (w->v.message_buf[0])
        w->v.message = w->v.message_buf;
    make_hints(w);

    const struct atom_reader_model reader = {
        .read = text_read, .size = text_size, .marks = text_marks,
        .click = on_click, .hover = on_hover, .key = window_key,
        .columns = on_columns, .data = w};
    const struct atom_find_bar_model bar = {.done = bar_done, .step = bar_step, .data = w};
    atom_style(win, "flush");
    atom_widget *box = atom_box_add(win, ATOM_VERTICAL);
    atom_expand(box, 1, 1);
    atom_box_padding_set(box, 0);
    atom_box_spacing_set(box, 0);
    w->header = atom_win_header_add(box, "tam-view", VIEW_VERSION);
    w->reader = atom_reader_add(box, &reader);
    atom_guide_bind(box, request_guide, w);
    w->bar = atom_find_bar_add(box, &bar);
    w->status = atom_status_add(box);
    if (!w->header || !w->reader || !w->bar || !w->status ||
        atom_on(w->reader, ATOM_CHANGED, on_scroll, w) != 0 ||
        atom_on(win, ATOM_CLOSE, on_close, w) != 0) {
        errno = ENOMEM;
        return -1;
    }
    atom_win_prepare_layout_set(win, on_layout, w);
    atom_win_button_press_set(win, on_button, w);
    atom_focus(w->reader);
    show_title(w);
    w->keys_fd = tam_tui_keys_watch(w->actions);
    if (w->keys_fd >= 0)
        atom_loop_watch(atom_main_loop(), w->keys_fd, ATOM_FD_READ, on_keys_file, w);
    return 0;
}

void window_close(struct window *w)
{
    int error = errno;
    struct atom_loop *loop = atom_main_loop();
    w->over = true;
    if (w->input_fd >= 0)
        atom_loop_unwatch(loop, w->input_fd);
    if (w->keys_fd >= 0) {
        atom_loop_unwatch(loop, w->keys_fd);
        close(w->keys_fd);
    }
    atom_loop_timer_cancel(loop, w->timer);
    atom_loop_timer_cancel(loop, w->later);
    tam_loop_defer_cancel(loop, work_on, w);
    tam_loop_defer_cancel(loop, after_layout, w);
    tam_loop_defer_cancel(loop, open_menu, w);
    tam_loop_defer_cancel(loop, ask_first, w);
    tam_watch_free(w->watch);
    free(w->real);
    atom_del(w->win);
    tam_tui_actions_free(w->actions);
    view_close(&w->v);
    errno = error;
}

int view_window(const struct view_input *inputs, size_t count,
                struct view_options opts, char *why, size_t why_cap)
{
    static struct window w; /* a page of rows is too much for some stacks */
    atom_widget *win = atom_init() == 0
                       ? atom_win_add("tam-view", APP_ID, WIDTH, HEIGHT) : NULL;
    if (!win) {
        snprintf(why, why_cap, "%s", atom_error());
        atom_shutdown();
        return VIEW_NO_WINDOW;
    }
    /* What it starts opens in windows too. */
    (void)tam_ui_pass_on(TAM_UI_GUI);
    int result = window_open(&w, win, inputs, count, opts);
    int error = errno;
    if (result == 0) {
        int code = atom_run();
        error = w.error;
        if (error != 0) {
            result = -1;
        } else if (code != 0 && !w.over && !atom_display_closed()) {
            fprintf(stderr, "tam-view: %s\n", atom_error());
            result = 1;
        }
    }
    window_close(&w);
    atom_shutdown();
    errno = error;
    return result;
}
