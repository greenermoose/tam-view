/* The viewer without a screen. See core.h. */
#include "core.h"

#include <tam_pager.h>
#include <tam_tty.h>

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#define MARK_PREV 52
#define LINE_BUF_MAX (16 * 1024 * 1024)
#define ROW_INDEX_MAX_BYTES (4 * 1024 * 1024)
#define HISTORY_MAX 256
#define ANCHOR_WINDOW (1024 * 1024)

static int read_logical_line(struct view *p, off_t start,
                             size_t *out_len, off_t *next_line);
static void ensure_rendered(struct view *p, struct file_entry *f);

off_t view_line_start(struct tam_source *s, off_t p)
{
    while (p > 0) {
        int b = tam_source_byte(s, p - 1);
        if (b == '\n')
            break;
        if (b < 0)
            return b == TAM_RENDER_ERROR ? -1 : p;
        p--;
    }
    return p;
}

static int row_next(struct view *p, struct tam_position row,
                    struct tam_position *next)
{
    if (p->layout)
        return p->layout->next(p->layout->data, row, next);
    return tam_render_row_h(p->source, row, p->width, p->h_offset, p->chop,
                            NULL, next);
}

// Walk only the physical lines needed for this movement. For a wrapped
// line, a ring keeps the last requested row starts in bounded memory.
int view_back(struct view *p, struct tam_position end, int count,
                struct tam_position *out)
{
    if (p->layout && count > 0)
        return p->layout->back(p->layout->data, end, count, out);
    struct tam_position starts[MAX_ROWS];
    while ((end.byte || end.tab_left) && count > 0) {
        off_t offset = view_line_start(p->source, end.byte);
        if (offset < 0)
            return -1;
        if (offset == end.byte && end.tab_left == 0 && offset > 0) {
            offset = view_line_start(p->source, offset - 1);
            if (offset < 0)
                return -1;
        }

        struct tam_position row = {.byte = offset};
        int next_slot = 0;
        int saved = 0;
        while (tam_position_compare(row, end) < 0) {
            struct tam_position next;
            int result = row_next(p, row, &next);
            if (result == TAM_RENDER_ERROR)
                return -1;
            if (result != TAM_RENDER_ROW)
                break;
            starts[next_slot] = row;
            next_slot = (next_slot + 1) % count;
            if (saved < count)
                saved++;
            row = next;
        }
        if (saved == count) {
            *out = starts[next_slot];
            return 0;
        }
        count -= saved;
        end = (struct tam_position){.byte = offset};
    }
    *out = end;
    return 0;
}

/* The first row of a screen that ends at end. */
static int page_back(struct view *p, struct tam_position end,
                     struct tam_position *out)
{
    return p->layout ? p->layout->back(p->layout->data, end, 0, out)
                     : view_back(p, end, p->height, out);
}

static int align(struct view *p, struct tam_position target, struct tam_position *out)
{
    if (p->layout)
        return p->layout->align(p->layout->data, target, out);
    off_t offset = view_line_start(p->source, target.byte);
    if (offset < 0)
        return -1;
    struct tam_position row = {.byte = offset};
    if (p->h_offset > 0 || p->chop) {
        *out = row;
        return 0;
    }
    while (tam_position_compare(row, target) < 0) {
        struct tam_position next;
        int result = row_next(p, row, &next);
        if (result == TAM_RENDER_ERROR)
            return -1;
        if (result != TAM_RENDER_ROW || tam_position_compare(next, target) > 0)
            break;
        row = next;
    }
    *out = row;
    return 0;
}

static int page_overlap(const struct view *p)
{
    unsigned long limit = (unsigned long)(p->height - 1);
    return (int)(p->opts.page_overlap < limit ? p->opts.page_overlap : limit);
}

static int page_up(struct view *p)
{
    int overlap = page_overlap(p);
    if (!p->layout)
        return view_back(p, p->top, p->height - overlap, &p->top);
    // Rows differ in height, so fill the screen above the rows to repeat.
    struct tam_position end = p->top, up;
    for (int i = 0; i < overlap; i++)
        if (row_next(p, end, &end) != TAM_RENDER_ROW)
            break;
    if (page_back(p, end, &up) < 0)
        return -1;
    if (tam_position_compare(up, p->top) >= 0)
        return view_back(p, p->top, 1, &p->top);
    p->top = up;
    return 0;
}

static int read_logical_line(struct view *p, off_t start,
                             size_t *out_len, off_t *next_line);

void view_line_matches(struct view *p, off_t ls,
                                 struct tam_render_styles *out)
{
    out->count = 0;
    size_t len = 0;
    off_t next_line = 0;
    if (read_logical_line(p, ls, &len, &next_line) != TAM_RENDER_ROW)
        return;
    const char *line = p->search.line;
    size_t pos = 0;
    while (pos <= len) {
        regmatch_t m;
        int flags = pos > 0 ? REG_NOTBOL : 0;
        if (regexec(&p->search.regex, line + pos, 1, &m, flags) != 0)
            break;
        size_t ms = pos + (size_t)m.rm_so;
        size_t me = pos + (size_t)m.rm_eo;
        if (me > ms) {
            off_t abs_s = ls + (off_t)ms;
            off_t abs_e = ls + (off_t)me;
            unsigned char st = (p->search.hit >= 0 && abs_s == p->search.hit)
                               ? TAM_RENDER_STYLE_SEARCH_CUR : TAM_RENDER_STYLE_SEARCH;
            if (!tam_render_styles_push(out, abs_s, abs_e, st))
                break;
            pos = me;
        } else {
            pos = ms + 1;
        }
    }
}

bool view_has_attention(const struct view *p)
{
    const struct file_entry *cur = &p->files[p->file_index];
    return cur->render_mode && cur->has_rendered &&
           (cur->rendered_format == TAM_RENDER_FORMAT_MARKDOWN ||
            cur->rendered_format == TAM_RENDER_FORMAT_HTML);
}

const struct tam_render_links *view_links(const struct view *p)
{
    const struct file_entry *cur = &p->files[p->file_index];
    return (cur->render_mode && cur->has_rendered &&
            cur->rendered_links.count > 0)
           ? &cur->rendered_links : NULL;
}

static void invalidate_row_index(struct file_entry *f)
{
    f->row_index_valid = false;
}

/* The next line of the text, whatever its rows. */
static int line_next(struct tam_source *s, struct tam_position line,
                     struct tam_position *next)
{
    off_t at = line.byte;
    int b;
    while ((b = tam_source_byte(s, at)) >= 0 && b != '\n')
        at++;
    if (b == TAM_RENDER_ERROR || (b < 0 && at == line.byte))
        return b;
    *next = (struct tam_position){.byte = b < 0 ? at : at + 1};
    return TAM_RENDER_ROW;
}

static void ensure_row_index(struct view *p)
{
    struct file_entry *cur = &p->files[p->file_index];
    if (cur->row_index_valid &&
        (p->layout || (cur->row_index_width == p->width &&
                       cur->row_index_h_offset == p->h_offset &&
                       cur->row_index_chop == p->chop)) &&
        cur->row_index_render == cur->render_mode) {
        return;
    }
    cur->row_index_valid = false;
    if (!p->source->eof || !cur->source.eof)
        return;
    off_t sz = tam_source_size(p->source);
    if (sz < 0 || sz > ROW_INDEX_MAX_BYTES)
        return;

    cur->row_count = 0;
    struct tam_position pos = {0};
    for (;;) {
        struct tam_position next;
        int r = p->layout ? line_next(p->source, pos, &next) : row_next(p, pos, &next);
        if (r == TAM_RENDER_EOF)
            break;
        if (r != TAM_RENDER_ROW)
            return;
        if (cur->row_count == cur->row_cap) {
            size_t ncap = cur->row_cap ? cur->row_cap * 2 : 128;
            struct tam_position *grown = realloc(cur->row_index, ncap * sizeof(*grown));
            if (!grown)
                return;
            cur->row_index = grown;
            cur->row_cap = ncap;
        }
        cur->row_index[cur->row_count++] = pos;
        pos = next;
    }
    cur->row_index_width = p->width;
    cur->row_index_h_offset = p->h_offset;
    cur->row_index_chop = p->chop;
    cur->row_index_render = cur->render_mode;
    cur->row_index_valid = true;
}

static size_t row_index_lookup(const struct file_entry *cur, struct tam_position pos)
{
    if (!cur->row_index_valid || cur->row_count == 0)
        return 0;
    size_t lo = 0, hi = cur->row_count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (tam_position_compare(cur->row_index[mid], pos) <= 0)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo;
}

static bool row_byte_range(struct view *p, struct tam_position row,
                           off_t *start_out, off_t *end_out)
{
    struct tam_position next;
    if (row_next(p, row, &next) != TAM_RENDER_ROW)
        return false;
    *start_out = row.byte;
    *end_out = next.byte;
    return true;
}

static ssize_t find_link_on_row(struct view *p, struct tam_position row, bool last)
{
    const struct tam_render_links *lk = view_links(p);
    if (!lk || lk->span_count == 0)
        return -1;
    off_t rs = 0, re = 0;
    if (!row_byte_range(p, row, &rs, &re) || re <= rs)
        return -1;

    size_t lo = 0, hi = lk->span_count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (lk->spans[mid].end <= rs)
            lo = mid + 1;
        else
            hi = mid;
    }
    ssize_t found = -1;
    for (size_t i = lo; i < lk->span_count && lk->spans[i].start < re; i++) {
        found = (ssize_t)lk->spans[i].link_index;
        if (!last)
            return found;
    }
    return found;
}

static bool step_link_on_row(struct view *p, int dir)
{
    const struct tam_render_links *lk = view_links(p);
    if (!lk || lk->span_count == 0)
        return false;
    off_t rs = 0, re = 0;
    if (!row_byte_range(p, p->attn, &rs, &re) || re <= rs)
        return false;

    ssize_t first = -1, last = -1, prev = -1, next = -1;
    bool on_row = false;
    size_t lo = 0, hi = lk->span_count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (lk->spans[mid].end <= rs)
            lo = mid + 1;
        else
            hi = mid;
    }
    for (size_t i = lo; i < lk->span_count && lk->spans[i].start < re; i++) {
        ssize_t idx = (ssize_t)lk->spans[i].link_index;
        if (first < 0)
            first = idx;
        last = idx;
        if (idx < p->focused_link)
            prev = idx;
        else if (idx == p->focused_link)
            on_row = true;
        else if (next < 0)
            next = idx;
    }
    if (first < 0)
        return false;
    if (!on_row) {
        p->focused_link = dir > 0 ? first : last;
        return true;
    }
    if (dir > 0) {
        if (next < 0)
            return false;
        p->focused_link = next;
        return true;
    }
    if (prev < 0)
        return false;
    p->focused_link = prev;
    return true;
}

void view_catch_link(struct view *p, int dir)
{
    if (!view_has_attention(p)) {
        p->focused_link = -1;
        return;
    }
    p->focused_link = find_link_on_row(p, p->attn, dir < 0);
}

static void restore_link_on_attn(struct view *p, ssize_t previous_link)
{
    const struct tam_render_links *links = view_links(p);
    off_t start, end;
    if (links && previous_link >= 0 && (size_t)previous_link < links->count &&
        row_byte_range(p, p->attn, &start, &end)) {
        for (size_t i = 0; i < links->span_count; i++) {
            if (links->spans[i].link_index == (size_t)previous_link &&
                links->spans[i].start < end && links->spans[i].end > start) {
                p->focused_link = previous_link;
                break;
            }
        }
    }
}

const char *view_notice(struct view *p, int page_state)
{
    const char *message = p->message;
    if (p->prompt == PROMPT_MARK_SET) {
        message = "mark: ";
    } else if (p->prompt == PROMPT_MARK_GOTO) {
        message = "goto mark: ";
    } else if (p->prompt == PROMPT_COLON) {
        message = ":";
    } else if (p->job == JOB_SEARCH) {
        message = "Searching... (Esc cancels)";
    } else if (!message && p->no_file) {
        message = "No file is open";
    } else if (!message && p->files[p->file_index].watch_unavailable) {
        message = "File unavailable (waiting for it to return)";
    } else if (!message && p->following) {
        message = "Waiting for data... (Esc to stop, q to quit)";
    } else if (!message && (page_state == TAM_RENDER_WAIT || p->job != JOB_IDLE)) {
        message = "Waiting for input... (q quits)";
    } else if (!message && p->count) {
        snprintf(p->status_left, sizeof(p->status_left), "%ju", (uintmax_t)p->count);
        message = p->status_left;
    }
    return message;
}

void view_where(struct view *p, struct view_place *out)
{
    struct file_entry *cur = &p->files[p->file_index];
    *out = (struct view_place){0};
    ensure_row_index(p);
    out->known = cur->row_index_valid;
    if (out->known) {
        out->total = cur->row_count;
        if (p->next.count > 0 && out->total > 0) {
            out->top = row_index_lookup(cur, p->next.rows[0]);
            out->bottom = row_index_lookup(cur, p->next.rows[p->next.count - 1]);
            out->line = row_index_lookup(cur, p->attn);
        }
    } else if (p->next.count > 0) {
        out->top = 1;
        out->bottom = (size_t)p->next.count;
        out->line = 1;
        for (int i = 0; i < p->next.count; i++) {
            if (tam_position_equal(p->next.rows[i], p->attn)) {
                out->line = (size_t)i + 1;
                break;
            }
        }
    }
}

void view_status(struct view *p, int page_state)
{
    const char *message = view_notice(p, page_state);
    p->status_version = message == NULL;
    if (!message) {
        struct view_place at;
        view_where(p, &at);

        char label_buf[SEARCH_SIZE + 64];
        if (p->cli_file_count > 1 && p->file_index < p->cli_file_count) {
            snprintf(label_buf, sizeof(label_buf), "(file %zu of %zu) %s",
                     p->file_index + 1, p->cli_file_count, p->label);
        } else {
            snprintf(label_buf, sizeof(label_buf), "%s", p->label);
        }

        const struct tam_render_links *lk = view_links(p);
        const char *hint = (view_has_attention(p) && lk &&
                            p->focused_link >= 0 &&
                            (size_t)p->focused_link < lk->count)
                           ? lk->items[p->focused_link].url : NULL;

        tam_pager_footer_t footer = {
            .label = label_buf,
            .has_attn = view_has_attention(p),
            .attn_line = at.line,
            .top_line = at.top,
            .bot_line = at.bottom,
            .total_lines = at.total,
            .total_known = at.known,
            .link_hint = hint
        };
        tam_pager_format_footer(p->status_left, sizeof(p->status_left),
                                p->width > 12 ? p->width - 11 : p->width,
                                &footer);
        return;
    }
    if (message != p->status_left)
        snprintf(p->status_left, sizeof(p->status_left), "%s", message);
}

/* Note the text of the line at start. False for a blank one. */
static bool capture_line(struct view *p, off_t start, struct viewport_anchor *anchor)
{
    size_t length = 0;
    bool text = false;
    for (; length < sizeof(anchor->text); length++) {
        int b = tam_source_byte(p->source, start + (off_t)length);
        if (b < 0 || b == '\n')
            break;
        anchor->text[length] = (unsigned char)b;
        text |= b != ' ' && b != '\t' && b != '\r';
    }
    anchor->line_byte = start;
    anchor->length = length;
    return text;
}

void view_capture(struct view *p)
{
    struct file_entry *file = &p->files[p->file_index];
    struct viewport_anchor *anchor = &file->anchor;
    *anchor = (struct viewport_anchor){0};
    file->attn_anchor = *anchor;
    if (p->next.count == 0)
        return;
    // The footer already indexes ordinary pages. Keep tail updates
    // on large raw logs from indexing everything just to save an anchor.
    if (file->render_mode || tam_source_size(p->source) <= TAM_SOURCE_BLOCK)
        ensure_row_index(p);
    size_t display_line = row_index_lookup(file, p->next.rows[0]);
    anchor->display_line = display_line;
    if (p->layout) {
        off_t start = view_line_start(p->source, p->attn.byte);
        if (start >= 0 && capture_line(p, start, &file->attn_anchor))
            file->attn_anchor.row_offset = p->attn.byte - start;
        else
            file->attn_anchor.length = 0;
        file->attn_anchor.display_line = row_index_lookup(file, p->attn);
    }
    off_t previous = -1;
    for (int row = 0; row < p->next.count; row++) {
        off_t start = view_line_start(p->source, p->next.rows[row].byte);
        if (start < 0 || start == previous)
            continue;
        previous = start;
        if (capture_line(p, start, anchor)) {
            anchor->row_offset = p->next.rows[row].byte - start;
            anchor->rows_above = row;
            return;
        }
    }
    *anchor = (struct viewport_anchor){.display_line = display_line};
}

static void save_jump_mark(struct view *p)
{
    p->marks[MARK_PREV] = (struct mark){
        .set = true,
        .file = p->file_index,
        .pos = p->top,
        .h_offset = p->h_offset
    };
}

static int mark_index(int c)
{
    if (c >= 'a' && c <= 'z')
        return c - 'a';
    if (c >= 'A' && c <= 'Z')
        return 26 + (c - 'A');
    if (c == '\'')
        return MARK_PREV;
    return -1;
}

static struct tam_source *active_source(struct file_entry *f)
{
    return (f->render_mode && f->has_rendered) ? &f->rendered : &f->source;
}

static void use_source(struct view *p, struct file_entry *f)
{
    p->source = active_source(f);
    if (p->layout)
        p->layout->source(p->layout->data);
}

static int pump_ready_source(struct tam_source *s)
{
    while (s->spool && !s->eof) {
        struct pollfd fd = {.fd = s->input, .events = POLLIN};
        int ready = poll(&fd, 1, 0);
        if (ready < 0 && errno == EINTR)
            continue;
        if (ready < 0)
            return -1;
        if (ready == 0)
            break;
        if (tam_source_pump(s) < 0)
            return -1;
    }
    return 0;
}

static bool same_at_any_width(const struct tam_render_blocks *blocks)
{
    for (size_t i = 0; i < blocks->count; i++)
        if (blocks->items[i].kind == TAM_RENDER_BLOCK_TABLE ||
            blocks->items[i].kind == TAM_RENDER_BLOCK_RULE)
            return false;
    return true;
}

static void ensure_rendered(struct view *p, struct file_entry *f)
{
    if (f->source.spool && !f->source.eof) {
        if (pump_ready_source(&f->source) < 0)
            return;
    }
    if (!f->render_inited) {
        if (p->opts.mode == VIEW_MODE_RAW) {
            f->render_inited = true;
            f->render_mode = false;
            f->force_render = false;
        } else if (p->opts.mode == VIEW_MODE_RENDER) {
            if (f->source.spool && f->source.size == 0 && !f->source.eof)
                return;
            f->render_inited = true;
            f->render_mode = true;
            f->force_render = true;
            f->doc_kind = view_doc_detect(f->path, &f->source);
            f->doc_checked = true;
        } else {
            if (f->source.spool && f->source.size == 0 && !f->source.eof)
                return;
            f->render_inited = true;
            f->doc_kind = view_doc_detect(f->path, &f->source);
            f->doc_checked = true;
            if (f->doc_kind != VIEW_DOC_NONE) {
                f->render_mode = true;
            } else {
                enum tam_render_format fmt = tam_render_detect_format(f->path, &f->source, false);
                f->render_mode = (fmt != TAM_RENDER_FORMAT_RAW);
            }
            f->force_render = false;
        }
    }
    if (!f->render_mode)
        return;
    if (f->source.spool && f->source.size == 0 && !f->source.eof)
        return;
    if (!f->doc_checked) {
        f->doc_kind = view_doc_detect(f->path, &f->source);
        f->doc_checked = true;
    }
    if (f->doc_kind != VIEW_DOC_NONE && f->source.spool && !f->source.eof)
        return;
    if (f->has_rendered && !f->render_stale &&
        (f->any_width || f->rendered_width == p->width) &&
        (!f->source.spool || f->rendered_size == f->source.size))
        return;
    struct tam_source rendered;
    struct tam_render_styles styles = {0};
    struct tam_render_links links = {0};
    struct tam_render_blocks blocks = {0};
    enum tam_render_format format = TAM_RENDER_FORMAT_RAW;
    int rc;
    if (f->doc_kind != VIEW_DOC_NONE) {
        if (!f->doc_extracted || f->render_stale) {
            free(f->doc_text);
            f->doc_text = NULL;
            f->doc_text_len = 0;
            f->doc_is_markdown = false;
            char msg[320];
            char *md = NULL;
            size_t md_len = 0;
            enum view_doc_status st = view_doc_extract(f->doc_kind, f->path,
                                                       &f->source, f->named,
                                                       &md, &md_len,
                                                       msg, sizeof(msg));
            if (st == VIEW_DOC_OK) {
                f->doc_text = md;
                f->doc_text_len = md_len;
                f->doc_is_markdown = true;
            } else {
                size_t mlen = strlen(msg);
                f->doc_text = malloc(mlen + 2);
                if (f->doc_text) {
                    memcpy(f->doc_text, msg, mlen);
                    f->doc_text[mlen] = '\n';
                    f->doc_text[mlen + 1] = '\0';
                    f->doc_text_len = mlen + 1;
                }
                f->doc_is_markdown = false;
            }
            f->doc_extracted = true;
        }
        if (!f->doc_text) {
            errno = ENOMEM;
            rc = -1;
        } else {
            rc = view_doc_render_buffer(f->doc_text, f->doc_text_len,
                                        f->doc_is_markdown, p->width,
                                        p->opts.ascii, &rendered, &styles,
                                        &links, p->layout ? &blocks : NULL,
                                        &format);
        }
    } else {
        bool saved_eof = f->source.eof;
        f->source.eof = true;
        rc = p->layout
             ? tam_render_source_reader(&f->source, f->path, p->width,
                                        f->force_render, &rendered, &styles,
                                        &links, &blocks, &format)
             : tam_render_source(&f->source, f->path, p->width, p->opts.ascii,
                                 f->force_render, &rendered, &styles, &links,
                                 &format);
        f->source.eof = saved_eof;
    }
    if (rc == 0) {
        if (f->has_rendered) {
            tam_source_close(&f->rendered);
            tam_render_styles_free(&f->rendered_styles);
            tam_render_links_free(&f->rendered_links);
            tam_render_blocks_free(&f->rendered_blocks);
        }
        f->rendered = rendered;
        f->rendered_styles = styles;
        f->rendered_links = links;
        f->rendered_blocks = blocks;
        f->any_width = p->layout && same_at_any_width(&blocks);
        f->render_count++;
        f->rendered_format = format;
        f->has_rendered = true;
        f->render_stale = false;
        f->rendered_width = p->width;
        f->rendered_size = f->source.size;
        invalidate_row_index(f);
    } else {
        snprintf(p->message_buf, sizeof(p->message_buf),
                 "Render failed: %s", strerror(errno));
        p->message = p->message_buf;
    }
}

int view_watch(struct view *p, bool switching);

static int switch_file(struct view *p, size_t target)
{
    if (target >= p->file_count) {
        p->message = "No such file";
        return -1;
    }
    if (target == p->file_index)
        return 0;

    struct file_entry *cur = &p->files[p->file_index];
    cur->top = p->top;
    cur->attn = p->attn;
    cur->h_offset = p->h_offset;

    struct file_entry *dst = &p->files[target];
    if (!dst->opened) {
        if (!strcmp(dst->path, "-")) {
            p->message = "Cannot reopen standard input";
            return -1;
        }
        int fd = tam_source_open_file(dst->path);
        if (fd < 0) {
            snprintf(p->message_buf, sizeof(p->message_buf), "%s: %s",
                     dst->path, strerror(errno));
            p->message = p->message_buf;
            return -1;
        }
        int opened = p->opts.no_watch ? tam_source_snapshot(&dst->source, fd)
                                     : tam_source_open(&dst->source, fd);
        if (opened < 0) {
            int err = errno;
            close(fd);
            snprintf(p->message_buf, sizeof(p->message_buf), "%s: %s",
                     dst->path, strerror(err));
            p->message = p->message_buf;
            return -1;
        }
        if (p->opts.no_watch) {
            close(fd);
        } else {
            dst->fd = fd;
            dst->own_fd = true;
        }
        dst->opened = true;
    }

    p->file_index = target;
    use_source(p, dst);
    p->top = dst->top;
    p->attn = dst->attn;
    p->h_offset = dst->h_offset;
    p->label = dst->path;
    p->message = NULL;
    p->search.hit = -1;
    p->focused_link = -1;
    p->following = false;
    p->hold_eof = false;
    p->job = JOB_IDLE;
    p->redraw = true;
    p->dirty = true;
    if (view_watch(p, true) < 0)
        return -1;
    ensure_rendered(p, dst);
    use_source(p, dst);
    if (align(p, p->top, &p->top) < 0)
        return -1;
    if (align(p, p->attn, &p->attn) < 0)
        return -1;
    view_catch_link(p, 1);
    return 0;
}

static bool push_history(struct view *p)
{
    struct file_entry *cur = &p->files[p->file_index];
    if (p->history_count >= HISTORY_MAX) {
        memmove(&p->history[0], &p->history[1],
                (p->history_count - 1) * sizeof(p->history[0]));
        p->history_count--;
    } else if (p->history_count == p->history_cap) {
        size_t ncap = p->history_cap ? p->history_cap * 2 : 16;
        struct nav_entry *grown = realloc(p->history, ncap * sizeof(*grown));
        if (!grown)
            return false;
        p->history = grown;
        p->history_cap = ncap;
    }
    p->history[p->history_count++] = (struct nav_entry){
        .file_index = p->file_index,
        .top = p->top,
        .attn = p->attn,
        .h_offset = p->h_offset,
        .render_mode = cur->render_mode
    };
    return true;
}

static int jump_to_anchor(struct view *p, const char *frag, bool record_history)
{
    struct file_entry *cur = &p->files[p->file_index];
    if (!cur->render_mode || !cur->has_rendered) {
        p->message = "Anchors require rendered view";
        return 0;
    }
    const char *decoded = frag;
    const struct tam_render_links *lk = &cur->rendered_links;
    for (size_t i = 0; i < lk->anchor_count; i++) {
        if (strcasecmp(lk->anchors[i].id, decoded) == 0) {
            if (record_history && !push_history(p)) {
                p->message = "Out of memory";
                return 0;
            }
            save_jump_mark(p);
            struct tam_position target = {.byte = lk->anchors[i].byte};
            if (align(p, target, &p->top) < 0)
                return -1;
            p->attn = p->top;
            p->h_offset = 0;
            p->search.hit = -1;
            p->redraw = true;
            view_catch_link(p, 1);
            return 0;
        }
    }
    snprintf(p->message_buf, sizeof(p->message_buf),
             "Anchor not found: #%s", decoded);
    p->message = p->message_buf;
    return 0;
}

static ssize_t find_or_add_file(struct view *p, const char *path)
{
    for (size_t i = 0; i < p->file_count; i++) {
        if (strcmp(p->files[i].path, path) == 0)
            return (ssize_t)i;
    }
    if (p->file_count == p->file_cap) {
        size_t ncap = p->file_cap ? p->file_cap * 2 : 8;
        struct file_entry *grown = realloc(p->files, ncap * sizeof(*grown));
        if (!grown) {
            p->message = "Out of memory";
            return -1;
        }
        p->files = grown;
        p->file_cap = ncap;
        p->source = active_source(&p->files[p->file_index]);
    }
    char *copy = strdup(path);
    if (!copy) {
        p->message = "Out of memory";
        return -1;
    }
    size_t idx = p->file_count++;
    p->files[idx] = (struct file_entry){
        .path = copy,
        .own_path = true,
        .named = true,
        .fd = -1
    };
    return (ssize_t)idx;
}

/* Take back a file that find_or_add_file added. */
static void forget_file(struct view *p, size_t index, size_t previous_count)
{
    if (index != previous_count || p->file_count <= previous_count)
        return;
    if (p->files[index].own_path)
        free((void *)p->files[index].path);
    p->file_count = previous_count;
}

int view_open_first(struct view *p, const char *path)
{
    const char *home = getenv("HOME");
    char full[4096];
    bool at_home = path[0] == '~' && path[1] == '/' && home && *home;
    int length = snprintf(full, sizeof(full), "%s%s", at_home ? home : "",
                          at_home ? path + 1 : path);
    if (length <= 0)
        return 0;
    if ((size_t)length >= sizeof(full)) {
        p->message = "The file name is too long";
        return 0;
    }
    size_t previous_count = p->file_count;
    ssize_t index = find_or_add_file(p, full);
    if (index < 0)
        return 0;
    if (switch_file(p, (size_t)index) < 0) {
        forget_file(p, (size_t)index, previous_count);
        return 0;
    }
    p->no_file = false;
    p->cli_file_count = 0; // the blank page is not one of the files
    return 0;
}

int view_follow_link(struct view *p)
{
    const struct tam_render_links *lk = view_links(p);
    if (!lk || p->focused_link < 0 || (size_t)p->focused_link >= lk->count) {
        p->message = "No link highlighted";
        return 0;
    }
    const char *url = lk->items[p->focused_link].url;
    tam_uri_kind_t kind = tam_uri_classify(url);
    if (kind == TAM_URI_INVALID) {
        p->message = "Unsupported link scheme";
        return 0;
    }
    if (kind == TAM_URI_EXTERNAL) {
        char safe[SEARCH_SIZE];
        tam_render_label(safe, sizeof(safe), p->width > 22 ? p->width - 22 : 40, url);
        if (!p->pending_external || strcmp(p->pending_external, url) != 0) {
            free(p->pending_external);
            p->pending_external = strdup(url);
            if (!p->pending_external) {
                p->message = "Out of memory";
                return 0;
            }
            p->external_armed = true;
            snprintf(p->message_buf, sizeof(p->message_buf),
                     "Press again to open: %s", safe);
            p->message = p->message_buf;
            return 0;
        }
        free(p->pending_external);
        p->pending_external = NULL;
        if (tam_uri_open_external(url) < 0) {
            p->message = "Could not open external link";
            return 0;
        }
        snprintf(p->message_buf, sizeof(p->message_buf), "Started opener: %s", safe);
        p->message = p->message_buf;
        return 0;
    }
    if (kind == TAM_URI_ANCHOR) {
        char decoded[256];
        tam_uri_percent_decode(url + 1, strlen(url + 1), decoded, sizeof(decoded));
        return jump_to_anchor(p, decoded, true);
    }

    char target_path[4096];
    char frag[256];
    if (tam_uri_resolve_local(p->files[p->file_index].path, url,
                              target_path, sizeof(target_path),
                              frag, sizeof(frag)) < 0) {
        p->message = "Invalid link path";
        return 0;
    }
    if (target_path[0] == '\0')
        return frag[0] ? jump_to_anchor(p, frag, true) : 0;

    size_t prev_count = p->file_count;
    ssize_t target_idx = find_or_add_file(p, target_path);
    if (target_idx < 0)
        return 0;

    bool history_full = p->history_count >= HISTORY_MAX;
    struct nav_entry oldest = {0};
    if (history_full)
        oldest = p->history[0];
    if (!push_history(p)) {
        p->message = "Out of memory";
        return 0;
    }
    if (switch_file(p, (size_t)target_idx) < 0) {
        if (p->history_count > 0)
            p->history_count--;
        if (history_full) {
            memmove(&p->history[1], &p->history[0],
                    p->history_count * sizeof(p->history[0]));
            p->history[0] = oldest;
            p->history_count++;
        }
        forget_file(p, (size_t)target_idx, prev_count);
        return 0;
    }
    if (frag[0])
        return jump_to_anchor(p, frag, false);
    return 0;
}

static int go_back(struct view *p)
{
    if (p->history_count == 0) {
        p->message = "No link history";
        return 0;
    }
    struct nav_entry e = p->history[p->history_count - 1];
    if (e.file_index != p->file_index && switch_file(p, e.file_index) < 0)
        return 0;
    p->history_count--;
    struct file_entry *cur = &p->files[p->file_index];
    if (cur->render_mode != e.render_mode) {
        cur->render_mode = e.render_mode;
        if (cur->render_mode)
            ensure_rendered(p, cur);
        use_source(p, cur);
        invalidate_row_index(cur);
    }
    p->top = e.top;
    p->attn = e.attn;
    p->h_offset = e.h_offset;
    p->search.hit = -1;
    p->redraw = true;
    if (align(p, p->top, &p->top) < 0 || align(p, p->attn, &p->attn) < 0)
        return -1;
    view_catch_link(p, 1);
    return 0;
}

static int move_attn_down(struct view *p)
{
    if (step_link_on_row(p, 1)) {
        p->redraw = true;
        return 0;
    }
    struct tam_position next;
    int r = row_next(p, p->attn, &next);
    if (r != TAM_RENDER_ROW)
        return r == TAM_RENDER_ERROR ? -1 : 0;
    if (next.tab_left == 0) {
        int b = tam_source_byte(p->source, next.byte);
        if (b == TAM_RENDER_EOF)
            return 0;
        if (b < 0)
            return b == TAM_RENDER_ERROR ? -1 : 0;
    }
    p->attn = next;
    bool in_view = false;
    if (p->current.valid) {
        for (int i = 0; i < p->current.count; i++) {
            if (tam_position_equal(p->current.rows[i], p->attn)) {
                in_view = true;
                break;
            }
        }
    }
    if (!in_view) {
        struct tam_position new_top, end;
        if (p->layout) {
            // Show the whole row, which may be taller than the ones above.
            if (row_next(p, p->attn, &end) == TAM_RENDER_ROW &&
                page_back(p, end, &p->top) < 0)
                return -1;
        } else if (row_next(p, p->top, &new_top) == TAM_RENDER_ROW) {
            p->top = new_top;
        }
    }
    view_catch_link(p, 1);
    p->redraw = true;
    return 0;
}

static int move_attn_up(struct view *p)
{
    if (step_link_on_row(p, -1)) {
        p->redraw = true;
        return 0;
    }
    if (p->attn.byte == 0 && p->attn.tab_left == 0)
        return 0;
    struct tam_position prev;
    if (view_back(p, p->attn, 1, &prev) < 0)
        return -1;
    p->attn = prev;
    if (tam_position_compare(p->attn, p->top) < 0)
        p->top = p->attn;
    view_catch_link(p, -1);
    p->redraw = true;
    return 0;
}

static int cycle_link(struct view *p, int dir)
{
    const struct tam_render_links *lk = view_links(p);
    if (!lk || lk->count == 0) {
        p->message = "No links in document";
        return 0;
    }
    ssize_t target = -1;
    if (p->focused_link < 0) {
        if (dir > 0) {
            for (size_t i = 0; i < lk->count; i++) {
                if (lk->items[i].first_byte >= p->attn.byte) {
                    target = (ssize_t)i;
                    break;
                }
            }
            if (target < 0)
                target = 0;
        } else {
            for (size_t i = lk->count; i > 0; i--) {
                if (lk->items[i - 1].first_byte <= p->attn.byte) {
                    target = (ssize_t)(i - 1);
                    break;
                }
            }
            if (target < 0)
                target = (ssize_t)(lk->count - 1);
        }
    } else if (dir > 0) {
        target = (p->focused_link + 1) % (ssize_t)lk->count;
    } else {
        target = (p->focused_link + (ssize_t)lk->count - 1) % (ssize_t)lk->count;
    }

    p->focused_link = target;
    struct tam_position lpos = {.byte = lk->items[target].first_byte};
    if (align(p, lpos, &p->attn) < 0)
        return -1;
    bool in_view = false;
    if (p->current.valid) {
        for (int i = 0; i < p->current.count; i++) {
            if (tam_position_equal(p->current.rows[i], p->attn)) {
                in_view = true;
                break;
            }
        }
    }
    if (!in_view)
        p->top = p->attn;
    p->redraw = true;
    return 0;
}

static bool compile_regex(struct view *p, const char *pattern)
{
    regex_t re;
    int rc = regcomp(&re, pattern, REG_EXTENDED | REG_NEWLINE);
    if (rc != 0) {
        char err[256];
        regerror(rc, &re, err, sizeof(err));
        snprintf(p->message_buf, sizeof(p->message_buf),
                 "Invalid pattern: %s", err);
        p->message = p->message_buf;
        return false;
    }
    if (p->search.valid)
        regfree(&p->search.regex);
    p->search.regex = re;
    p->search.valid = true;
    return true;
}

static void start_search(struct view *p, int direction, bool repeat)
{
    struct search *s = &p->search;
    p->message = NULL;
    if (!s->valid) {
        p->message = "No previous search";
        return;
    }
    s->highlight = true;
    p->redraw = true;
    s->direction = direction;

    off_t anchor = repeat && s->hit >= 0 ? s->hit : p->top.byte;
    if (repeat && s->hit >= 0 && direction > 0)
        anchor++;
    s->anchor = anchor;
    s->first_line = true;
    off_t start = view_line_start(p->source, anchor);
    if (start < 0)
        start = 0;
    p->cursor = (struct tam_position){.byte = start};
    p->job = JOB_SEARCH;
}

static int read_logical_line(struct view *p, off_t start,
                             size_t *out_len, off_t *next_line)
{
    struct search *find = &p->search;
    size_t len = 0;
    off_t pos = start;
    for (;;) {
        int b = tam_source_byte(p->source, pos);
        if (b == TAM_RENDER_WAIT || b == TAM_RENDER_ERROR)
            return b;
        if (b == TAM_RENDER_EOF) {
            if (pos == start)
                return TAM_RENDER_EOF;
            *next_line = pos;
            break;
        }
        pos++;
        if (b == '\n') {
            if (len > 0 && find->line[len - 1] == '\r')
                len--;
            *next_line = pos;
            break;
        }
        if (len + 1 >= find->line_cap) {
            size_t new_cap = find->line_cap ? find->line_cap * 2 : 4096;
            if (new_cap > LINE_BUF_MAX)
                new_cap = LINE_BUF_MAX;
            if (len + 1 >= new_cap) {
                // Truncate very long binary lines for regex matching.
                continue;
            }
            char *grown = realloc(find->line, new_cap);
            if (!grown)
                return TAM_RENDER_ERROR;
            find->line = grown;
            find->line_cap = new_cap;
        }
        find->line[len++] = b == 0 ? 1 : (char)b;
    }
    if (!find->line) {
        find->line = malloc(1);
        if (!find->line)
            return TAM_RENDER_ERROR;
        find->line_cap = 1;
    }
    find->line[len] = '\0';
    *out_len = len;
    return TAM_RENDER_ROW;
}

static bool match_forward(regex_t *re, const char *line, size_t len,
                          size_t min_col, size_t *match_col)
{
    size_t pos = 0;
    while (pos <= len) {
        regmatch_t m;
        int flags = pos > 0 ? REG_NOTBOL : 0;
        if (regexec(re, line + pos, 1, &m, flags) != 0)
            return false;
        size_t start = pos + (size_t)m.rm_so;
        if (start >= min_col) {
            *match_col = start;
            return true;
        }
        pos = start + 1;
    }
    return false;
}

static bool match_backward(regex_t *re, const char *line, size_t len,
                           size_t max_col, size_t *match_col)
{
    bool found = false;
    size_t pos = 0;
    while (pos <= len && pos < max_col) {
        regmatch_t m;
        int flags = pos > 0 ? REG_NOTBOL : 0;
        if (regexec(re, line + pos, 1, &m, flags) != 0)
            break;
        size_t start = pos + (size_t)m.rm_so;
        if (start >= max_col)
            break;
        *match_col = start;
        found = true;
        pos = start + 1;
    }
    return found;
}

static int step_search(struct view *p)
{
    struct search *find = &p->search;
    for (int lines = 0; lines < 64; lines++) {
        if (find->direction < 0 && find->first_line &&
            find->anchor == p->cursor.byte) {
            if (p->cursor.byte == 0) {
                p->message = "Pattern not found";
                p->job = JOB_IDLE;
                p->dirty = true;
                return TAM_RENDER_ROW;
            }
            off_t prev = view_line_start(p->source, p->cursor.byte - 1);
            if (prev < 0)
                return TAM_RENDER_ERROR;
            p->cursor.byte = prev;
            find->first_line = false;
            find->anchor = -1;
        }

        size_t len = 0;
        off_t next_line = 0;
        int rc = read_logical_line(p, p->cursor.byte, &len, &next_line);
        if (rc == TAM_RENDER_WAIT || rc == TAM_RENDER_ERROR)
            return rc;
        if (rc == TAM_RENDER_EOF) {
            p->message = "Pattern not found";
            p->job = JOB_IDLE;
            p->dirty = true;
            return TAM_RENDER_ROW;
        }

        size_t match_col = 0;
        bool matched = false;
        if (find->direction > 0) {
            size_t min_col = find->first_line && find->anchor > p->cursor.byte
                             ? (size_t)(find->anchor - p->cursor.byte) : 0;
            matched = match_forward(&find->regex, find->line, len,
                                    min_col, &match_col);
        } else {
            size_t max_col = find->first_line && find->anchor >= 0
                             ? (size_t)(find->anchor - p->cursor.byte)
                             : SIZE_MAX;
            matched = match_backward(&find->regex, find->line, len,
                                     max_col, &match_col);
        }

        if (matched) {
            save_jump_mark(p);
            find->hit = p->cursor.byte + (off_t)match_col;
            struct tam_position hit = {.byte = find->hit};
            if (align(p, hit, &p->top) < 0)
                return TAM_RENDER_ERROR;
            p->attn = p->top;
            view_catch_link(p, 1);
            p->job = JOB_IDLE;
            p->dirty = true;
            return TAM_RENDER_ROW;
        }

        find->first_line = false;
        if (find->direction > 0) {
            p->cursor.byte = next_line;
        } else if (p->cursor.byte == 0) {
            p->message = "Pattern not found";
            p->job = JOB_IDLE;
            p->dirty = true;
            return TAM_RENDER_ROW;
        } else {
            off_t prev = view_line_start(p->source, p->cursor.byte - 1);
            if (prev < 0)
                return TAM_RENDER_ERROR;
            p->cursor.byte = prev;
        }
    }
    return TAM_RENDER_ROW;
}

static int last_page(struct view *p, struct tam_position end)
{
    p->job = JOB_IDLE;
    p->dirty = true;
    p->files[p->file_index].page_top_valid = false;
    if (page_back(p, end, &p->top) < 0)
        return -1;
    if (view_has_attention(p)) {
        if (view_back(p, end, 1, &p->attn) < 0)
            return -1;
        view_catch_link(p, -1);
    }
    return 0;
}

static bool anchor_matches(struct tam_source *source, off_t offset,
                           const struct viewport_anchor *anchor)
{
    for (size_t i = 0; i < anchor->length; i++) {
        if (tam_source_byte(source, offset + (off_t)i) != anchor->text[i])
            return false;
    }
    if (anchor->length == sizeof(anchor->text))
        return true;
    int after = tam_source_byte(source, offset + (off_t)anchor->length);
    return after == '\n' || after == TAM_RENDER_EOF;
}

static off_t find_anchor(struct tam_source *source,
                         const struct viewport_anchor *anchor, off_t size)
{
    if (anchor->length == 0 || size == 0)
        return -1;
    off_t old = anchor->line_byte;
    if (old < size && (old == 0 || tam_source_byte(source, old - 1) == '\n') &&
        anchor_matches(source, old, anchor))
        return old;

    off_t center = old < size ? old : size - 1;
    off_t start = size <= ROW_INDEX_MAX_BYTES || center <= ANCHOR_WINDOW
                  ? 0 : center - ANCHOR_WINDOW;
    off_t end = size <= ROW_INDEX_MAX_BYTES || size - center <= ANCHOR_WINDOW
                ? size : center + ANCHOR_WINDOW;
    off_t best = -1;
    off_t distance = 0;
    bool line = start == 0 || tam_source_byte(source, start - 1) == '\n';
    for (off_t offset = start; offset < end; offset++) {
        off_t gap = offset < old ? old - offset : offset - old;
        if (line && (best < 0 || gap < distance) &&
            anchor_matches(source, offset, anchor)) {
            best = offset;
            distance = gap;
        }
        int b = tam_source_byte(source, offset);
        if (b < 0)
            break;
        line = b == '\n';
    }
    return best;
}

/* Find a row again. *row is where it was. */
static int restore_row(struct view *p, const struct viewport_anchor *anchor,
                       struct tam_position *row)
{
    off_t size = tam_source_size(p->source);
    if (size < 0)
        return -1;
    if (size == 0) {
        *row = (struct tam_position){0};
        return 0;
    }
    off_t match = find_anchor(p->source, anchor, size);
    if (match >= 0) {
        off_t offset = anchor->row_offset < size - match ? anchor->row_offset : 0;
        if (align(p, (struct tam_position){.byte = match + offset}, row) < 0)
            return -1;
        return view_back(p, *row, anchor->rows_above, row);
    }
    if (anchor->display_line) {
        ensure_row_index(p);
        struct file_entry *file = &p->files[p->file_index];
        if (file->row_index_valid && file->row_count) {
            size_t line = anchor->display_line < file->row_count
                          ? anchor->display_line : file->row_count;
            *row = file->row_index[line - 1];
            return 0;
        }
    }
    struct tam_position target = *row;
    if (target.byte >= size)
        target = (struct tam_position){.byte = size - 1};
    return align(p, target, row);
}

int view_watch(struct view *p, bool switching)
{
    struct file_entry *file = &p->files[p->file_index];
    if (!file->named || p->opts.no_watch)
        return 0;
    bool had_revision = file->watch.sample != NULL;
    int replacement;
    int change = watch_check(&file->watch, file->path, file->fd, &replacement);
    if (change < 0) {
        if (errno != EAGAIN && !file->watch_unavailable) {
            file->watch_unavailable = true;
            p->dirty = true;
        }
        return 0;
    }
    if (file->watch_unavailable) {
        file->watch_unavailable = false;
        p->dirty = true;
    }
    if (change == WATCH_UNCHANGED)
        return 0;

    if (replacement >= 0) {
        tam_source_close(&file->source);
        if (file->own_fd)
            close(file->fd);
        file->source = (struct tam_source){
            .input = replacement, .fd = replacement, .eof = true, .block = -1
        };
        file->fd = replacement;
        file->own_fd = true;
    }
    file->source.size = file->watch.stat.st_size;
    file->source.block = -1;
    file->source.used = 0;
    // Preserve reads from pseudo-files whose stat size is zero.
    unsigned char first;
    file->source.bounded = file->source.size != 0 ||
                           pread(file->fd, &first, 1, 0) == 0;
    if (!had_revision)
        return 0;

    bool tail = p->following || p->job == JOB_GO_END || (!switching && change == WATCH_APPEND &&
                                 p->current.valid &&
                                 p->current.at_eof);
    bool rendered = file->render_mode;
    file->render_stale = true;
    invalidate_row_index(file);
    p->message = NULL;
    ensure_rendered(p, file);
    use_source(p, file);
    p->job = JOB_IDLE;
    p->search.hit = -1;
    p->focused_link = -1;
    free(p->pending_external);
    p->pending_external = NULL;
    p->dirty = true;
    p->redraw = true;
    if (tail) {
        p->cursor = (struct tam_position){0};
        p->job = JOB_GO_END;
        return 0;
    }
    p->keep_top = true;
    if ((change != WATCH_APPEND || rendered) &&
        restore_row(p, &file->anchor, &p->top) < 0)
        return -1;
    p->attn = p->top;
    view_catch_link(p, 1);
    return 0;
}

int view_step(struct view *p)
{
    struct file_entry *cur = &p->files[p->file_index];
    struct tam_source *s = p->source;
    if (p->job == JOB_GO_END) {
        if (!p->following && (!s->eof || !cur->source.eof))
            return TAM_RENDER_WAIT;
        off_t size = 0;
        if (tam_source_refresh(s, &size) < 0)
            return TAM_RENDER_ERROR;
        if (size != p->follow_size)
            use_source(p, cur);
        p->follow_size = size;
        if (size || s->spool)
            return last_page(p, (struct tam_position){.byte = size}) < 0
                       ? TAM_RENDER_ERROR : TAM_RENDER_ROW;
        // Some seekable pseudo-files report size zero despite having content.
    }

    if (p->job == JOB_ADVANCE || p->job == JOB_PAGE_FORWARD) {
        bool full_page = p->job == JOB_PAGE_FORWARD;
        int overlap = full_page ? page_overlap(p) : 0;
        // Save the new top as we scan, then confirm there is a new row.
        while (p->remaining) {
            struct tam_position next;
            int result = row_next(p, p->cursor, &next);
            if (result == TAM_RENDER_EOF)
                goto advance_eof;
            if (result != TAM_RENDER_ROW)
                return result;
            p->cursor = next;
            p->remaining--;
            if (full_page && p->remaining == (unsigned)overlap)
                p->page_target = next;
        }
        if (p->cursor.tab_left == 0) {
            int next = tam_source_byte(s, p->cursor.byte);
            if (next == TAM_RENDER_EOF)
                goto advance_eof;
            if (next < 0)
                return next;
        }
        p->top = full_page ? p->page_target : p->cursor;
        cur->page_top_valid = full_page;
        if (full_page)
            cur->page_top = p->top;
        if (view_has_attention(p)) {
            p->attn = p->top;
            view_catch_link(p, 1);
            p->redraw = true;
        }
        p->scroll = true;
        p->dirty = true;
        p->job = JOB_IDLE;
        return TAM_RENDER_ROW;

advance_eof:
        if (!full_page)
            return last_page(p, p->cursor) < 0 ? TAM_RENDER_ERROR : TAM_RENDER_ROW;
        // EOF is already visible. Keep the same page.
        p->job = JOB_IDLE;
        p->dirty = true;
        return TAM_RENDER_ROW;
    }

    if (p->job == JOB_SEARCH)
        return step_search(p);

    for (int i = 0; i < TAM_SOURCE_BLOCK; i++) {
        off_t offset = p->cursor.byte;
        int b = offset < 0 ? TAM_RENDER_EOF : tam_source_byte(s, offset);
        if (b == TAM_RENDER_WAIT || b == TAM_RENDER_ERROR)
            return b;
        if (b == TAM_RENDER_EOF)
            return last_page(p, p->cursor) < 0 ? TAM_RENDER_ERROR : TAM_RENDER_ROW;
        p->cursor.byte++;
        if (p->job == JOB_GO_LINE && b == '\n' && --p->remaining == 0) {
            p->top = p->cursor;
            if (view_has_attention(p)) {
                p->attn = p->top;
                view_catch_link(p, 1);
                p->redraw = true;
            }
            break;
        }
        if (i == TAM_SOURCE_BLOCK - 1)
            return TAM_RENDER_ROW;
    }
    p->job = JOB_IDLE;
    p->dirty = true;
    return TAM_RENDER_ROW;
}

static int handle_mark_prompt(struct view *p, tam_key_event_t key, int c)
{
    enum prompt mode = p->prompt;
    p->prompt = PROMPT_NONE;
    if (key.type == TAM_KEY_ESC)
        return 0;

    int idx = mark_index(c);
    if (mode == PROMPT_MARK_SET) {
        if (idx < 0 || idx == MARK_PREV) {
            p->message = "Invalid mark";
            return 0;
        }
        p->marks[idx] = (struct mark){
            .set = true,
            .file = p->file_index,
            .pos = p->top,
            .h_offset = p->h_offset
        };
        return 0;
    }

    if (idx < 0) {
        p->message = "Invalid mark";
        return 0;
    }
    struct mark target = p->marks[idx];
    if (!target.set) {
        p->message = "Mark not set";
        return 0;
    }
    save_jump_mark(p);
    if (target.file != p->file_index && switch_file(p, target.file) < 0)
        return 0;
    p->top = target.pos;
    p->h_offset = target.h_offset;
    p->redraw = true;
    p->search.hit = -1;
    return align(p, p->top, &p->top);
}

static void handle_colon_prompt(struct view *p, tam_key_event_t key, int c)
{
    uint64_t count = p->count;
    p->count = 0;
    p->prompt = PROMPT_NONE;
    if (key.type == TAM_KEY_ESC)
        return;

    if (c == 'n') {
        size_t step = count ? (size_t)count : 1;
        if (p->file_index >= p->cli_file_count || count > SIZE_MAX ||
            step >= p->cli_file_count - p->file_index) {
            p->message = "No next file";
            return;
        }
        (void)switch_file(p, p->file_index + step);
    } else if (c == 'p') {
        size_t step = count ? (size_t)count : 1;
        if (p->file_index >= p->cli_file_count ||
            step > p->file_index || count > SIZE_MAX) {
            p->message = "No previous file";
            return;
        }
        (void)switch_file(p, p->file_index - step);
    } else if (c == 'x') {
        size_t target = count ? (size_t)(count - 1) : 0;
        if (target >= p->cli_file_count || count > SIZE_MAX) {
            p->message = "No such file";
            return;
        }
        (void)switch_file(p, target);
    } else if (c == 'f') {
        char name[SEARCH_SIZE + 1];
        tam_render_label(name, sizeof(name), p->width, p->label);
        if (p->cli_file_count > 1 && p->file_index < p->cli_file_count) {
            snprintf(p->message_buf, sizeof(p->message_buf),
                     "file %zu of %zu: %s", p->file_index + 1,
                     p->cli_file_count, name);
        } else {
            snprintf(p->message_buf, sizeof(p->message_buf), "%s", name);
        }
        p->message = p->message_buf;
    } else if (c == 'q') {
        p->quit = true;
    } else {
        p->message = "Unknown command";
    }
}

int view_key(struct view *p, tam_key_event_t key)
{
    p->dirty = true;
    int c = key.type == TAM_KEY_CHAR && !key.mods && key.codepoint < 128
            ? (int)key.codepoint : 0;
    /* tam-idol keys: Ctrl+P pauses (as the shell's VSUSP does); Ctrl+Z is
     * Undo, which a read-only viewer does not have, so it does nothing. */
    if (key.type == TAM_KEY_CHAR && key.mods == TAM_MOD_CTRL &&
        key.codepoint == 'p') {
        p->pause = true;
        return 0;
    }
    if (key.type == TAM_KEY_CHAR && key.mods == TAM_MOD_CTRL &&
        key.codepoint == 'z')
        return 0;
    if (p->prompt == PROMPT_MARK_SET || p->prompt == PROMPT_MARK_GOTO)
        return handle_mark_prompt(p, key, c);
    if (p->prompt == PROMPT_COLON) {
        handle_colon_prompt(p, key, c);
        return 0;
    }
    if (c == 'q' || (key.type == TAM_KEY_CHAR && key.mods == TAM_MOD_CTRL &&
                     key.codepoint == 'q')) {
        p->quit = true;
        return 0;
    }
    if (key.type == TAM_KEY_ESC) {
        if (p->following) {
            p->following = false;
            p->hold_eof = true;
            p->job = JOB_IDLE;
            p->message = "Follow stopped";
        } else if (p->job != JOB_IDLE) {
            p->job = JOB_IDLE;
            p->message = "Canceled";
        } else if (p->search.highlight) {
            p->search.highlight = false;
            p->search.hit = -1;
            p->redraw = true;
            p->message = "Highlight cleared";
        } else {
            p->message = NULL; // such as an external link's "Press again"
        }
        p->count = 0;
        return 0;
    }
    if (p->job != JOB_IDLE || p->following)
        return 0;

    p->hold_eof = false;
    p->message = NULL;
    if (c >= '0' && c <= '9') {
        if (p->count <= (UINT64_MAX - (unsigned)(c - '0')) / 10)
            p->count = p->count * 10 + (unsigned)(c - '0');
        return 0;
    }
    if (c == ':') {
        p->prompt = PROMPT_COLON;
        return 0;
    }

    uint64_t count = p->count;
    p->count = 0;
    int movement = 0;
    bool page = false;
    bool attn_mode = view_has_attention(p);

    if (key.type == TAM_KEY_TAB) {
        return cycle_link(p, (key.mods & TAM_MOD_SHIFT) ? -1 : 1);
    } else if (c == 'o') {
        return view_follow_link(p);
    } else if (key.type == TAM_KEY_BACKSPACE) {
        return go_back(p);
    } else if (key.type == TAM_KEY_RIGHT && !(key.mods & TAM_MOD_SHIFT) &&
               attn_mode && p->focused_link >= 0) {
        return view_follow_link(p);
    } else if (key.type == TAM_KEY_LEFT && !(key.mods & TAM_MOD_SHIFT) &&
               p->h_offset == 0 && (p->history_count > 0 || attn_mode)) {
        return go_back(p);
    } else if (key.type == TAM_KEY_ENTER && attn_mode && p->focused_link >= 0) {
        return view_follow_link(p);
    } else if (key.type == TAM_KEY_DOWN || key.type == TAM_KEY_ENTER || c == 'j') {
        if (attn_mode)
            return move_attn_down(p);
        movement = 1;
    } else if (key.type == TAM_KEY_UP || c == 'k') {
        if (attn_mode)
            return move_attn_up(p);
        movement = -1;
    } else if (key.type == TAM_KEY_PAGE_DOWN || c == ' ') {
        if (p->current.at_eof)
            return 0;
        p->cursor = p->top;
        p->remaining = (unsigned)p->height;
        p->job = JOB_PAGE_FORWARD;
        if (p->search.hit >= 0) {
            p->search.hit = -1;
            p->redraw = true;
        }
        return 0;
    } else if (key.type == TAM_KEY_PAGE_UP || c == 'b') {
        movement = -1;
        page = true;
    } else if (c == 'd') {
        movement = (p->height + 1) / 2;
    } else if (c == 'u') {
        movement = -(p->height + 1) / 2;
    } else if (key.type == TAM_KEY_RIGHT || key.type == TAM_KEY_LEFT) {
        int step = count && count <= (uint64_t)INT_MAX
                   ? (int)count : (p->width > 1 ? p->width / 2 : 1);
        if (key.type == TAM_KEY_RIGHT) {
            p->h_offset = p->h_offset > INT_MAX - step
                          ? INT_MAX : p->h_offset + step;
        } else {
            p->h_offset = p->h_offset > step ? p->h_offset - step : 0;
        }
        p->redraw = true;
        return align(p, p->top, &p->top);
    } else if (c == 'S') {
        p->chop = !p->chop;
        p->redraw = true;
        p->message = p->chop ? "Chop long lines" : "Wrap long lines";
        return align(p, p->top, &p->top);
    } else if (c == 'R') {
        struct file_entry *cur = &p->files[p->file_index];
        cur->render_mode = !cur->render_mode;
        if (cur->render_mode) {
            cur->force_render = true;
            ensure_rendered(p, cur);
        }
        use_source(p, cur);
        invalidate_row_index(cur);
        p->top = (struct tam_position){0};
        p->attn = (struct tam_position){0};
        p->cursor = (struct tam_position){0};
        p->h_offset = 0;
        p->search.hit = -1;
        p->focused_link = -1;
        p->redraw = true;
        view_catch_link(p, 1);
        if (!p->message)
            p->message = cur->render_mode ? "Render mode" : "Raw mode";
        return 0;
    } else if (c == 'C') {
        p->opts.color = !p->opts.color;
        p->redraw = true;
        p->message = p->opts.color ? "Color on" : "Color off";
        return 0;
    } else if (key.type == TAM_KEY_HOME || c == '<') {
        save_jump_mark(p);
        p->search.hit = -1;
        p->cursor = (struct tam_position){0};
        p->top = p->cursor;
        p->attn = p->cursor;
        view_catch_link(p, 1);
        p->redraw = true;
    } else if (key.type == TAM_KEY_END) {
        save_jump_mark(p);
        p->cursor = (struct tam_position){0};
        p->job = JOB_GO_END;
    } else if (c == 'F') {
        if (p->opts.no_watch && p->files[p->file_index].named) {
            p->message = "Watch disabled (static snapshot)";
            return 0;
        }
        save_jump_mark(p);
        p->following = true;
        p->cursor = (struct tam_position){0};
        p->job = JOB_GO_END;
    } else if (c == 'm') {
        p->prompt = PROMPT_MARK_SET;
    } else if (c == '\'') {
        p->prompt = PROMPT_MARK_GOTO;
    } else if (c == '/' || c == '?' || (key.type == TAM_KEY_CHAR &&
                                        key.mods == TAM_MOD_CTRL &&
                                        key.codepoint == 'f')) {
        return view_ask(p, c == '?' ? PROMPT_FIND_BACKWARD : PROMPT_FIND_FORWARD,
                          c == '?' ? "?" : "/", "Find");
    } else if (c == 'n' || c == 'N') {
        start_search(p, c == 'n' ? p->search.original_direction
                                 : -p->search.original_direction, true);
    }

    if (movement) {
        if (movement < 0) {
            if ((page ? page_up(p) : view_back(p, p->top, -movement, &p->top)) < 0)
                return -1;
            if (attn_mode) {
                p->attn = p->top;
                view_catch_link(p, -1);
                p->redraw = true;
            }
        }
        if (movement > 0) {
            p->cursor = p->top;
            p->remaining = (unsigned)movement;
            p->job = JOB_ADVANCE;
        }
        if (p->search.hit >= 0) {
            p->search.hit = -1;
            p->redraw = true;
        }
    }
    return 0;
}

int view_ask(struct view *p, enum prompt prompt, const char *label,
             const char *submit)
{
    p->prompt = prompt;
    p->ask_label = label;
    p->ask_submit = submit;
    return 0;
}

int view_ask_text(struct view *p, const char *text)
{
    enum prompt prompt = p->prompt;
    p->prompt = PROMPT_NONE;
    p->message = NULL;
    if (prompt == PROMPT_GO_TO_LINE) {
        uint64_t line;
        if (tam_parse_u64(text, strlen(text), 10, 0, &line) != 0 || line == 0) {
            p->message = "Enter a positive line number";
            return 0;
        }
        save_jump_mark(p);
        p->search.hit = -1;
        p->cursor = (struct tam_position){0};
        p->remaining = line - 1;
        p->job = JOB_GO_LINE;
        return 0;
    }
    if (prompt == PROMPT_FIND_FORWARD || prompt == PROMPT_FIND_BACKWARD) {
        int direction = prompt == PROMPT_FIND_FORWARD ? 1 : -1;
        if (*text && !compile_regex(p, text))
            return 0;
        p->search.original_direction = direction;
        p->search.hit = -1;
        start_search(p, direction, false);
    }
    return 0;
}

void view_key_begin(struct view *p)
{
    p->external_armed = false;
}

void view_key_done(struct view *p)
{
    if (!p->external_armed) {
        free(p->pending_external);
        p->pending_external = NULL;
    }
}

bool view_current_line(struct view *p, const char **text, size_t *len)
{
    struct tam_position row = view_has_attention(p) ? p->attn : p->top;
    off_t start = view_line_start(p->source, row.byte);
    off_t next;
    if (start < 0 || read_logical_line(p, start, len, &next) != TAM_RENDER_ROW)
        return false;
    *text = p->search.line;
    return true;
}

bool view_watching(const struct view *p)
{
    return p->files[p->file_index].named && !p->opts.no_watch;
}

/* Input that is rendered as it arrives. */
static bool rendering_input(const struct file_entry *f)
{
    return (f->render_mode || !f->render_inited) && f->source.spool && !f->source.eof;
}

bool view_wants_input(const struct view *p, bool job_waits)
{
    const struct file_entry *f = &p->files[p->file_index];
    return !f->source.eof &&
           (rendering_input(f) || p->waiting || job_waits || p->following);
}

/* Fit the place to rows laid out anew, which may be fewer. */
static int fit_place(struct view *p, struct file_entry *f, bool rendered)
{
    if (rendered) {
        unsigned count = f->render_count;
        ensure_rendered(p, f);
        use_source(p, f);
        if (p->layout && count > 0 && f->render_count != count)
            // Tables of another width move the text below them.
            return restore_row(p, &f->anchor, &p->top) < 0 ||
                   restore_row(p, &f->attn_anchor, &p->attn) < 0 ? -1 : 0;
        off_t sz = tam_source_size(p->source);
        if (sz >= 0 && p->top.byte >= sz)
            p->top = (struct tam_position){0};
        if (sz >= 0 && p->attn.byte >= sz)
            p->attn = p->top;
    }
    if (align(p, p->top, &p->top) < 0 || align(p, p->attn, &p->attn) < 0)
        return -1;
    return 0;
}

int view_read_input(struct view *p)
{
    struct file_entry *f = &p->files[p->file_index];
    bool rendering = rendering_input(f);
    if (tam_source_pump(&f->source) < 0)
        return -1;
    if (p->layout)
        p->layout->source(p->layout->data);
    if (rendering) {
        if (pump_ready_source(&f->source) < 0)
            return -1;
        ssize_t previous_link = p->focused_link;
        if (fit_place(p, f, true) < 0)
            return -1;
        if (p->job == JOB_PAGE_FORWARD) {
            p->cursor = p->top;
            p->remaining = (unsigned)p->height;
        }
        view_catch_link(p, 1);
        restore_link_on_attn(p, previous_link);
        p->redraw = true;
        p->dirty = true;
    }
    if (p->following) {
        p->redraw = true;
        p->job = JOB_GO_END;
    } else if (p->waiting) {
        p->dirty = true;
        p->scroll = true;
    }
    return 0;
}

int view_resized(struct view *p)
{
    ssize_t previous_link = p->focused_link;
    struct file_entry *cur = &p->files[p->file_index];
    if (!p->layout)
        invalidate_row_index(cur);
    if (fit_place(p, cur, cur->render_mode) < 0)
        return -1;
    view_catch_link(p, 1);
    restore_link_on_attn(p, previous_link);
    return 0;
}

int view_open(struct view *p, const struct view_input *inputs, size_t count,
              struct view_options opts)
{
    struct file_entry *files = calloc(count, sizeof(*files));
    if (!files)
        return -1;
    for (size_t i = 0; i < count; i++) {
        files[i].path = inputs[i].path;
        files[i].fd = inputs[i].fd;
        files[i].named = inputs[i].named;
    }
    int opened = opts.no_watch && files[0].named
                 ? tam_source_snapshot(&files[0].source, inputs[0].fd)
                 : tam_source_open(&files[0].source, inputs[0].fd);
    if (opened < 0) {
        int err = errno;
        free(files);
        errno = err;
        return -1;
    }
    files[0].opened = true;
    *p = (struct view){
        .source = &files[0].source,
        .files = files,
        .file_count = count,
        .file_cap = count,
        .cli_file_count = count,
        .no_file = opts.ask_file,
        .focused_link = -1,
        .opts = opts,
        .label = files[0].path,
        .dirty = true
    };
    p->search.hit = -1;
    return 0;
}

int view_start(struct view *p)
{
    if (view_watch(p, true) < 0)
        return -1;
    ensure_rendered(p, &p->files[0]);
    use_source(p, &p->files[0]);
    view_catch_link(p, 1);
    if (p->no_file)
        view_ask(p, PROMPT_OPEN_FILE, "Open file", "Open");
    return 0;
}

void view_close(struct view *p)
{
    int error = errno;
    if (p->search.valid)
        regfree(&p->search.regex);
    free(p->search.line);
    free(p->history);
    free(p->pending_external);
    for (size_t i = 0; i < p->file_count; i++) {
        struct file_entry *f = &p->files[i];
        if (f->has_rendered) {
            tam_source_close(&f->rendered);
            tam_render_styles_free(&f->rendered_styles);
            tam_render_links_free(&f->rendered_links);
            tam_render_blocks_free(&f->rendered_blocks);
        }
        free(f->doc_text);
        free(f->row_index);
        watch_close(&f->watch);
        if (f->opened)
            tam_source_close(&f->source);
        if (f->own_fd && f->fd >= 0)
            close(f->fd);
        if (f->own_path)
            free((void *)f->path);
    }
    free(p->files);
    *p = (struct view){0};
    errno = error;
}
