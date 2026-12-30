#ifndef VIEW_CORE_H
#define VIEW_CORE_H

/* The viewer without a screen: the open files and their watching, what is
 * rendered, where the reader is, links, marks, search and what each key
 * does. A front end shows the page and passes keys on: src/pager.c does it
 * as text in a terminal, and src/window.c in a window. Nothing here may use
 * a terminal or a window. */

#include "view.h"

#include <tam_key.h>

#include <regex.h>
#include <stdint.h>

#define MAX_ROWS 512
#define MAX_COLUMNS 4096
#define SEARCH_SIZE 512
#define MARK_COUNT 53
#define ANCHOR_BYTES 256

/* Work that may take many steps, or wait for more input. */
enum job { JOB_IDLE, JOB_ADVANCE, JOB_PAGE_FORWARD, JOB_GO_LINE, JOB_GO_END, JOB_SEARCH };

/* What the next key or text is for. The first four ask for a line of text,
 * which the front end reads. */
enum prompt {
    PROMPT_NONE,
    PROMPT_FIND_FORWARD,
    PROMPT_FIND_BACKWARD,
    PROMPT_OPEN_FILE,
    PROMPT_GO_TO_LINE,
    PROMPT_MARK_SET,
    PROMPT_MARK_GOTO,
    PROMPT_COLON
};

/* The rows on the screen. The front end fills it in. */
struct page {
    struct tam_position rows[MAX_ROWS];
    int count;
    bool valid;
    bool at_eof;
    bool compact;
};

struct mark {
    bool set;
    size_t file;
    struct tam_position pos;
    int h_offset;
};

struct nav_entry {
    size_t file_index;
    struct tam_position top;
    struct tam_position attn;
    int h_offset;
    bool render_mode;
};

/* Enough of the text on the screen to find the place again after the file
 * is written anew. */
struct viewport_anchor {
    off_t line_byte;
    off_t row_offset;
    size_t display_line;
    size_t length;
    int rows_above;
    unsigned char text[ANCHOR_BYTES];
};

struct file_entry {
    const char *path;
    bool own_path;
    bool named;
    bool watch_unavailable;
    struct file_watch watch;
    struct viewport_anchor anchor;
    struct viewport_anchor attn_anchor; // only with a layout
    struct tam_source source;
    struct tam_source rendered;
    struct tam_render_styles rendered_styles;
    struct tam_render_links rendered_links;
    struct tam_render_blocks rendered_blocks; // only with a layout
    unsigned render_count;  // how often rendered is new
    bool any_width;         // rendered is the same at every width
    enum tam_render_format rendered_format;
    enum view_doc_kind doc_kind;
    bool doc_checked;
    bool doc_extracted;
    bool doc_is_markdown;
    char *doc_text;
    size_t doc_text_len;
    bool has_rendered;
    bool render_stale;
    int rendered_width;
    off_t rendered_size;
    bool render_mode;
    bool force_render;
    bool render_inited;
    int fd;
    bool opened;
    bool own_fd;
    struct tam_position top;
    struct tam_position attn;
    int h_offset;
    struct tam_position page_top;
    bool page_top_valid;
    struct tam_position *row_index;
    size_t row_count;
    size_t row_cap;
    bool row_index_valid;
    int row_index_width;
    int row_index_h_offset;
    bool row_index_chop;
    bool row_index_render;
};

struct search {
    regex_t regex;
    bool valid;
    bool highlight;
    int direction;
    int original_direction;
    off_t hit;
    off_t anchor;
    bool first_line;
    char *line;
    size_t line_cap;
};

/* Rows laid out by the front end, for a window with its own fonts. Then the
 * core renders for a program that wraps lines itself, positions are only the
 * byte a row starts at, and lines are counted as they are in the text. The
 * functions return what tam_render_row_h does, or -1 with errno. */
struct view_layout {
    /* p->source has other text, or its tables are new. */
    void (*source)(void *data);
    int (*next)(void *data, struct tam_position row, struct tam_position *next);
    /* Up by rows from end, or as far as fills the screen above it for 0. */
    int (*back)(void *data, struct tam_position end, int rows,
                struct tam_position *out);
    /* The row that shows a byte. */
    int (*align)(void *data, struct tam_position target, struct tam_position *out);
    void *data;
};

/* Where the page is in the text, counted from 1. */
struct view_place {
    size_t line, top, bottom, total;
    bool known; // total is not known for a large or unfinished file
};

struct view {
    struct tam_source *source;
    struct file_entry *files;
    size_t file_count;
    size_t file_cap;
    size_t cli_file_count;
    size_t file_index;
    struct view_options opts;
    const char *label;

    /* The place: the first row shown, the attention line and the link. */
    struct tam_position top;
    struct tam_position attn;
    ssize_t focused_link;
    int h_offset;
    bool chop;
    bool following;
    bool hold_eof;
    off_t follow_size;
    struct nav_entry *history;
    size_t history_count;
    size_t history_cap;
    struct mark marks[MARK_COUNT];
    struct search search;

    /* The screen. The front end sets the size in rows and columns, builds
     * the page to show in next and then makes it current. Without a layout,
     * rows are those of a terminal: width characters each. */
    const struct view_layout *layout;
    int height;
    int width;
    struct page current;
    struct page next;

    enum job job;
    struct tam_position cursor;
    struct tam_position page_target;
    uint64_t remaining;

    bool no_file; /* the page is blank until a file is named */

    enum prompt prompt;
    const char *ask_label;  /* set when the front end must read a line */
    const char *ask_submit;
    uint64_t count;

    const char *message;
    char message_buf[SEARCH_SIZE + 80];
    char status_left[SEARCH_SIZE + 80];
    bool status_version;
    char *pending_external;
    bool external_armed;

    /* What the front end must do. */
    bool waiting;
    bool dirty;
    bool scroll;
    bool redraw;
    bool keep_top;
    bool pause;
    bool quit;
};

/* Open the first of the inputs. Returns -1 with errno. */
int view_open(struct view *p, const struct view_input *inputs, size_t count,
              struct view_options opts);
void view_close(struct view *p);
/* Look at the first file and render it, once the size is known. */
int view_start(struct view *p);

/* Do what a key does. Call view_ask_text with the line read for a prompt. */
int view_key(struct view *p, tam_key_event_t key);
int view_ask(struct view *p, enum prompt prompt, const char *label,
             const char *submit);
int view_ask_text(struct view *p, const char *text);
/* The file named where there was none. A bad name leaves a message. */
int view_open_first(struct view *p, const char *path);
/* An external link opens on the second press. Anything done in between
 * calls this first and view_key_done last, and so takes the first back. */
void view_key_begin(struct view *p);
void view_key_done(struct view *p);

/* One step of the job. TAM_RENDER_WAIT means it needs more input. */
int view_step(struct view *p);
/* Whether the file on the screen must be read further, and what to do when
 * its input can be read. */
bool view_wants_input(const struct view *p, bool job_waits);
int view_read_input(struct view *p);
/* Look for a change to the file. switching: it was not on the screen. */
int view_watch(struct view *p, bool switching);
bool view_watching(const struct view *p);
/* Lay the place out again after the size changed. */
int view_resized(struct view *p);

int view_back(struct view *p, struct tam_position end, int count,
              struct tam_position *out);
off_t view_line_start(struct tam_source *s, off_t at);
void view_catch_link(struct view *p, int dir);
int view_follow_link(struct view *p);
bool view_has_attention(const struct view *p);
const struct tam_render_links *view_links(const struct view *p);
void view_line_matches(struct view *p, off_t ls, struct tam_render_styles *out);
void view_capture(struct view *p);
/* The line to copy. The text belongs to p until the next call. */
bool view_current_line(struct view *p, const char **text, size_t *len);
/* What to say instead of the place, or NULL. */
const char *view_notice(struct view *p, int page_state);
void view_where(struct view *p, struct view_place *out);
/* Put the message or the place in status_left. */
void view_status(struct view *p, int page_state);

#endif
