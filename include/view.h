#ifndef VIEW_H
#define VIEW_H

/* tam-view's own interfaces. The document source, layout and renderers are
 * libtam-render (tam_render.h). */

#include <tam_render.h>

#include <stdbool.h>
#include <stddef.h>
#include <sys/stat.h>
#include <sys/types.h>

struct file_watch {
    struct stat stat;
    unsigned char *sample;
    size_t sample_size;
};

enum watch_change { WATCH_UNCHANGED, WATCH_APPEND, WATCH_REWRITE };

// On success, replacement is -1 or an open descriptor owned by the caller.
int watch_check(struct file_watch *watch, const char *path, int fd,
                int *replacement);
void watch_close(struct file_watch *watch);

struct view_input {
    const char *path;
    int fd;
    bool named;
};

enum view_mode {
    VIEW_MODE_AUTO = 0,
    VIEW_MODE_RAW,
    VIEW_MODE_RENDER
};

enum view_color {
    VIEW_COLOR_AUTO = 0,
    VIEW_COLOR_ALWAYS,
    VIEW_COLOR_NEVER
};

enum view_hyperlinks {
    VIEW_HYPERLINKS_AUTO = 0,
    VIEW_HYPERLINKS_ALWAYS,
    VIEW_HYPERLINKS_NEVER
};

struct view_options {
    enum view_mode mode;
    unsigned long page_overlap;
    enum view_color color_mode;
    enum view_hyperlinks hyperlinks_mode;
    bool color;
    bool hyperlinks;
    bool ascii;
    bool linux_vt;
    bool quit_at_eof;
    bool no_watch;
    bool ask_file; /* nothing to show yet: ask which file to open */
};

enum view_doc_kind {
    VIEW_DOC_NONE = 0,
    VIEW_DOC_PDF,
    VIEW_DOC_DOCX,
    VIEW_DOC_LEGACY_DOC
};

enum view_doc_status {
    VIEW_DOC_OK = 0,
    VIEW_DOC_EMPTY,
    VIEW_DOC_UNAVAILABLE,
    VIEW_DOC_ERROR
};

enum view_doc_kind view_doc_detect(const char *path, struct tam_source *s);
enum view_doc_status view_doc_extract(enum view_doc_kind kind, const char *path,
                                      struct tam_source *s, bool named,
                                      char **out_md, size_t *out_len,
                                      char *msg, size_t msg_cap);
/* With blocks, for a program that wraps lines itself. */
int view_doc_render_buffer(const char *text, size_t len, bool is_markdown,
                           int width, bool ascii, struct tam_source *out,
                           struct tam_render_styles *styles,
                           struct tam_render_links *links,
                           struct tam_render_blocks *blocks,
                           enum tam_render_format *fmt_out);

int view_interactive(const struct view_input *inputs, size_t count, int tty,
                     struct view_options opts);
/* The same in a window. VIEW_NO_WINDOW when none can open, with the inputs
 * untouched and the reason in why. */
#define VIEW_NO_WINDOW (-2)
int view_window(const struct view_input *inputs, size_t count,
                struct view_options opts, char *why, size_t why_cap);

#endif
