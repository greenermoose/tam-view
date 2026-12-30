#ifndef VIEW_WINDOW_H
#define VIEW_WINDOW_H

/* The viewer in a window. main.c needs only view_window (view.h); the rest
 * is here for tests/test-window.c, which draws into memory. */

#include "core.h"

#include <atom/bars.h>
#include <atom/reader.h>

#include <tam_tui.h>
#include <tam_watch.h>

struct window {
    struct view v;
    struct view_layout layout;
    atom_widget *win, *header, *reader, *bar, *status;
    tam_tui_actions_t *actions;
    tam_tui_press_t press;
    int keys_fd;
    char hints[160];

    bool started;           /* the first size is known */
    bool laying_out;        /* inside the reader's own layout */
    enum prompt asking;     /* what the bar is open for */
    char find[SEARCH_SIZE]; /* the last search text */
    ssize_t hover;          /* the link under the pointer, or -1 */

    /* What the reader shows: the file, and its tables or 0 for none. */
    off_t shown_top;        /* the first whole row, or -1 */
    size_t shown_file;      /* index + 1 */
    unsigned shown_count;
    bool shown_marks;

    /* Changes to the file on the screen. */
    tam_watch_t *watch;
    int watch_ids[2];
    size_t watched_file;    /* index + 1 */
    size_t real_file;       /* the same, for real */
    char *real;             /* the file behind a link, also when it is gone */
    int timer;              /* only when the system cannot tell us */
    int64_t looked;         /* when the file was last read again */
    int later;              /* the timer for changes that came too soon */
    int input_fd;           /* being read, or -1 */

    bool over;
    int error;
};

/* Put the viewer in win. The inputs are as for view_window. -1 with errno. */
int window_open(struct window *w, atom_widget *win,
                const struct view_input *inputs, size_t count,
                struct view_options opts);
/* A key press in the document, as the reader reports it. */
bool window_key(void *data, const tam_key_event_t *key);
/* Do one action of the table by its name. */
void window_action(struct window *w, const char *id);
/* The line typed in the bar. A bad one leaves it open, with the reason. */
void window_answer(struct window *w, const char *text);
void window_close(struct window *w);

#endif
