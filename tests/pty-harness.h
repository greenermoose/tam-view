/* A small terminal for tests: it runs the viewer on a pseudo-terminal, reads
 * what the viewer draws, and fails on any control the viewer must not send.
 * Shared by test-pty.c and test-keys.c. */
#ifndef PTY_HARNESS_H
#define PTY_HARNESS_H

#include <errno.h>
#include <fcntl.h>
#include <ftw.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>

#include "pty-settle.h"

#define ROWS 10
#define COLS 60

static pid_t active;

// Files and folders made by temp_file and temp_folder. A failed test removes
// them, since "make prove" makes tests fail on purpose.
static char temp_names[8][64];
static int temp_count;

static inline int remove_one(const char *path, const struct stat *st, int type,
                             struct FTW *ftw)
{
    (void)st, (void)type, (void)ftw;
    return remove(path);
}

static inline void remove_tree(const char *path)
{
    nftw(path, remove_one, 8, FTW_DEPTH | FTW_PHYS);
}

static inline void check(bool ok, const char *what, int line)
{
    if (ok)
        return;
    fprintf(stderr, "PTY test line %d: %s\n", line, what);
    for (int i = 0; i < temp_count; i++)
        remove_tree(temp_names[i]);
    if (active > 0) {
        kill(active, SIGKILL);
        waitpid(active, NULL, 0);
    }
    exit(1);
}

#define CHECK(expr) check((expr), #expr, __LINE__)

static inline void remember_temp(const char *path)
{
    CHECK(temp_count < 8 && strlen(path) < sizeof(temp_names[0]));
    strcpy(temp_names[temp_count++], path);
}

// mkstemps and mkdtemp, with the name kept for a failed test to remove.
static inline int temp_file(char *path, int suffix)
{
    int fd = mkstemps(path, suffix);
    if (fd >= 0)
        remember_temp(path);
    return fd;
}

static inline char *temp_folder(char *path)
{
    if (!mkdtemp(path))
        return NULL;
    remember_temp(path);
    return path;
}

struct screen {
    char cell[ROWS][COLS + 1];
    bool styled[ROWS][COLS];
    int rows, cols, row, col;
    int escape, number;
    int sgr_params[8];
    int sgr_nparams;
    bool sgr_on;
    int sgr_count;
    char osc_buf[256];
    size_t osc_len;
    bool osc8_on;
    int osc8_open_count;
    int osc8_close_count;
    int scrolls; // line feeds at the bottom row that moved the screen up
    bool private_mode; // a CSI ? sequence is being read
    bool mouse_on, paste_on, cursor_hidden;
    int osc52_count;
    int sync_begin, sync_end; // DEC 2026 synchronized output brackets
};

struct terminal {
    int master, slave;
    pid_t child;
    struct termios initial;
    struct screen screen;
};

static inline void byte(struct screen *s, unsigned char c)
{
    if (s->escape == 1) {
        if (c == ']') {
            s->escape = 3;
            s->osc_len = 0;
            return;
        }
        CHECK(c == '[');
        s->escape = 2;
        s->number = 0;
        s->sgr_nparams = 0;
    } else if (s->escape == 3) {
        if (c == 27) {
            s->escape = 4;
            return;
        }
        if (s->osc_len + 1 < sizeof(s->osc_buf))
            s->osc_buf[s->osc_len++] = (char)c;
    } else if (s->escape == 4) {
        CHECK(c == '\\');
        s->osc_buf[s->osc_len] = '\0';
        if (!strncmp(s->osc_buf, "52;c;", 5)) {
            s->osc52_count++;
        } else if (!strncmp(s->osc_buf, "8;;", 3) && s->osc_buf[3] != '\0') {
            s->osc8_on = true;
            s->osc8_open_count++;
        } else {
            CHECK(!strcmp(s->osc_buf, "8;;"));
            s->osc8_on = false;
            s->osc8_close_count++;
        }
        s->escape = 0;
    } else if (s->escape == 2) {
        if (c >= '0' && c <= '9') {
            s->number = 10 * s->number + (c - '0');
            return;
        }
        if (c == '?' && !s->number && !s->private_mode) {
            s->private_mode = true;
            return;
        }
        if (s->private_mode) {
            CHECK(c == 'h' || c == 'l');
            if (s->number == 2026) {
                CHECK(c == 'h' ? s->sync_begin == s->sync_end
                              : s->sync_begin == s->sync_end + 1);
                if (c == 'h') s->sync_begin++;
                else s->sync_end++;
            } else if (s->number == 1006) {
                s->mouse_on = c == 'h';
            } else if (s->number == 2004) {
                s->paste_on = c == 'h';
            } else if (s->number == 25) {
                s->cursor_hidden = c == 'l';
            } else {
                CHECK(s->number == 1000 || s->number == 1002);
            }
            s->private_mode = false;
            s->escape = 0;
            return;
        }
        if (c == ';') {
            CHECK(s->sgr_nparams < 8);
            s->sgr_params[s->sgr_nparams++] = s->number;
            s->number = 0;
            return;
        }
        if (c == 'm') {
            CHECK(s->sgr_nparams < 8);
            s->sgr_params[s->sgr_nparams++] = s->number;
            s->sgr_count++;
            s->sgr_on = !(s->sgr_nparams == 1 && s->sgr_params[0] == 0);
            s->escape = 0;
            s->sgr_nparams = 0;
            return;
        }
        if (c == 'H') {
            CHECK(s->sgr_nparams == 1);
            s->row = s->sgr_params[0] > 0 ? s->sgr_params[0] - 1 : 0;
            s->col = s->number > 0 ? s->number - 1 : 0;
            CHECK(s->row < s->rows && s->col < s->cols);
            s->escape = 0;
            return;
        }
        CHECK(s->sgr_nparams == 0);
        int n = s->number ? s->number : 1;
        if (c == 'A') {
            s->row -= n;
            if (s->row < 0)
                s->row = 0;
        } else if (c == 'B') {
            s->row += n;
            if (s->row >= s->rows)
                s->row = s->rows - 1;
        } else {
            // Erasing past the cursor is allowed. Clearing or switching the
            // screen still fails the test.
            CHECK(c == 'K' && !s->number);
            memset(s->cell[s->row] + s->col, ' ', (size_t)(s->cols - s->col));
            memset(s->styled[s->row] + s->col, 0, (size_t)(s->cols - s->col));
        }
        if (s->col == s->cols)
            s->col--;
        s->escape = 0;
    } else if (c == 27) {
        s->escape = 1;
    } else if (c == '\r') {
        s->col = 0;
    } else if (c == '\n') {
        if (++s->row == s->rows) {
            s->row--;
            s->scrolls++;
            memmove(s->cell[0], s->cell[1], (size_t)(s->rows - 1) * sizeof(s->cell[0]));
            memset(s->cell[s->row], ' ', (size_t)s->cols);
            memmove(s->styled[0], s->styled[1], (size_t)(s->rows - 1) * sizeof(s->styled[0]));
            memset(s->styled[s->row], 0, (size_t)s->cols);
        }
    } else {
        CHECK(c >= ' ' && c <= '~');
        CHECK(s->col < s->cols);
        s->cell[s->row][s->col] = (char)c;
        s->styled[s->row][s->col] = s->sgr_on;
        s->col++;
    }
}

static inline void drain(struct terminal *t, int timeout)
{
    struct pollfd fd = {.fd = t->master, .events = POLLIN};
    int ready = poll(&fd, 1, timeout);
    if (ready < 0 && errno == EINTR)
        return;
    CHECK(ready >= 0);
    if (ready) {
        unsigned char buf[4096];
        ssize_t count = read(t->master, buf, sizeof(buf));
        CHECK(count > 0);
        for (ssize_t i = 0; i < count; i++)
            byte(&t->screen, buf[i]);
    }
}

// Let the viewer read `more` bytes past `before` and finish with them.
static inline void settle(struct terminal *t, unsigned long long before, size_t more)
{
    for (int i = 0; i < 5000 && !pty_settled(t->child, before + more); i++)
        drain(t, 1);
    CHECK(pty_settled(t->child, before + more));
    struct pollfd fd = {.fd = t->master, .events = POLLIN};
    while (poll(&fd, 1, 0) > 0 && (fd.revents & POLLIN))
        drain(t, 0);
}

// Wait until the viewer itself runs and waits for its first key.
static inline void started(struct terminal *t, const char *viewer)
{
    const char *name = strrchr(viewer, '/');
    char comm[64] = "";
    for (int i = 0; i < 5000; i++) {
        if (pty_proc(t->child, "comm", comm, sizeof(comm)) &&
            strncmp(comm, name ? name + 1 : viewer, strcspn(comm, "\n")) == 0)
            break;
        drain(t, 1);
    }
    settle(t, 0, 0);
}

static inline bool contains(struct terminal *t, int row, const char *expected)
{
    const char *text = t->screen.cell[row];
    size_t len = strlen(expected);
    return !strncmp(text, expected, len) ||
           (row == t->screen.rows - 1 && text[0] == ' ' &&
            !strncmp(text + 1, expected, len));
}

static inline void expect(struct terminal *t, int row, const char *expected)
{
    for (int i = 0; i < 60; i++) {
        if (contains(t, row, expected))
            return;
        drain(t, 50);
    }
    fprintf(stderr, "wanted row %d starting with [%s]\n", row, expected);
    for (int i = 0; i < t->screen.rows; i++)
        fprintf(stderr, "%d [%s]\n", i, t->screen.cell[i]);
    CHECK(false);
}

// Wait until the footer (row 5) shows `text`.
#define footer(t, text)                                                        \
    do {                                                                       \
        for (int i_ = 0; i_ < 3000 && !strstr((t)->screen.cell[5], text); i_++) \
            drain((t), 1);                                                     \
        if (!strstr((t)->screen.cell[5], text))                                 \
            fprintf(stderr, "footer wanted [%s], got [%s]\n",                   \
                    text, (t)->screen.cell[5]);                                 \
        CHECK(strstr((t)->screen.cell[5], text) != NULL);                      \
    } while (0)

static inline void expect_styled(struct terminal *t, int row, int col, bool want)
{
    for (int i = 0; i < 60; i++) {
        if (t->screen.styled[row][col] == want)
            return;
        drain(t, 50);
    }
    fprintf(stderr, "wanted styled[%d][%d] == %d\n", row, col, (int)want);
    CHECK(false);
}

static inline void send_key(struct terminal *t, const char *keys)
{
    CHECK(write(t->master, keys, strlen(keys)) == (ssize_t)strlen(keys));
}

static inline void size(struct terminal *t, int rows, int cols)
{
    CHECK(rows <= ROWS && cols <= COLS);
    t->screen.rows = rows;
    t->screen.cols = cols;
    if (t->screen.row >= rows)
        t->screen.row = rows - 1;
    if (t->screen.col >= cols)
        t->screen.col = cols - 1;
    struct winsize ws = {.ws_row = (unsigned short)rows,
                         .ws_col = (unsigned short)cols};
    CHECK(ioctl(t->slave, TIOCSWINSZ, &ws) == 0);
}

// Run the viewer with `args` (ending in NULL, without the program name).
static inline struct terminal start_argv(const char *viewer,
                                         const char *const args[], int input,
                                         int producer, const char *term_val,
                                         int rows, int cols,
                                         const char *prior_output)
{
    char *argv[16] = {(char *)viewer};
    for (int i = 0; args[i]; i++) {
        CHECK(i < 14);
        argv[i + 1] = (char *)args[i];
    }
    struct terminal t = {0};
    t.master = posix_openpt(O_RDWR | O_NOCTTY | O_CLOEXEC);
    CHECK(t.master >= 0);
    CHECK(grantpt(t.master) == 0 && unlockpt(t.master) == 0);
    const char *slave = ptsname(t.master);
    CHECK(slave);
    t.slave = open(slave, O_RDWR | O_NOCTTY | O_CLOEXEC);
    CHECK(t.slave >= 0 && tcgetattr(t.slave, &t.initial) == 0);
    for (int row = 0; row < ROWS; row++)
        memset(t.screen.cell[row], ' ', COLS);
    size(&t, rows, cols);
    if (prior_output)
        CHECK(write(t.slave, prior_output, strlen(prior_output)) ==
              (ssize_t)strlen(prior_output));

    t.child = fork();
    CHECK(t.child >= 0);
    if (t.child == 0) {
        CHECK(setsid() >= 0 && ioctl(t.slave, TIOCSCTTY, 0) == 0);
        CHECK(tcsetpgrp(t.slave, getpgrp()) == 0);
        CHECK(dup2(input >= 0 ? input : t.slave, STDIN_FILENO) >= 0);
        CHECK(dup2(t.slave, STDOUT_FILENO) >= 0);
        if (producer >= 0)
            close(producer);
        if (input >= 0)
            close(input);
        CHECK(setenv("TERM", term_val ? term_val : "linux", 1) == 0);
        execv(viewer, argv);
        _exit(127);
    }
    active = t.child;
    return t;
}

static inline struct terminal start_sized(const char *viewer, const char *path1,
                                          const char *path2, int input,
                                          int producer, const char *term_val,
                                          int rows, int cols,
                                          const char *prior_output)
{
    const char *args[] = {path1, path2, NULL};
    return start_argv(viewer, args, input, producer, term_val, rows, cols,
                      prior_output);
}

static inline struct terminal start_env(const char *viewer, const char *path1,
                                 const char *path2, int input, int producer,
                                 const char *term_val)
{
    return start_sized(viewer, path1, path2, input, producer, term_val,
                       4, 44, NULL);
}

static inline struct terminal start_args(const char *viewer, const char *path1,
                                  const char *path2, int input, int producer)
{
    return start_env(viewer, path1, path2, input, producer, "linux");
}

static inline struct terminal start(const char *viewer, const char *path,
                             int input, int producer)
{
    return start_args(viewer, path, NULL, input, producer);
}

static inline void restored(struct terminal *t)
{
    struct termios now;
    CHECK(tcgetattr(t->slave, &now) == 0);
    CHECK(now.c_iflag == t->initial.c_iflag && now.c_oflag == t->initial.c_oflag &&
          now.c_cflag == t->initial.c_cflag && now.c_lflag == t->initial.c_lflag);
    CHECK(memcmp(now.c_cc, t->initial.c_cc, sizeof(now.c_cc)) == 0);
}

static inline int wait_child(struct terminal *t, int options)
{
    int status;
    for (int i = 0; i < 3000; i++) {
        pid_t done = waitpid(t->child, &status, options | WNOHANG);
        CHECK(done >= 0);
        if (done) {
            if (!WIFSTOPPED(status))
                active = 0;
            return status;
        }
        drain(t, 1);
    }
    CHECK(false);
    return 0;
}

static inline void finish(struct terminal *t, int code, int row)
{
    int status = wait_child(t, 0);
    CHECK(WIFEXITED(status) && WEXITSTATUS(status) == code);
    restored(t);
    CHECK(!t->screen.sgr_on);
    CHECK(!t->screen.osc8_on);
    CHECK(write(t->slave, "shell> ", 7) == 7);
    expect(t, row, "shell> ");
}

static inline void close_terminal(struct terminal *t)
{
    close(t->master);
    close(t->slave);
}

static inline void write_file(const char *path, const char *text)
{
    int fd = open(path, O_WRONLY | O_TRUNC);
    CHECK(fd >= 0);
    CHECK(write(fd, text, strlen(text)) == (ssize_t)strlen(text));
    CHECK(close(fd) == 0);
}

static inline void append_file(const char *path, const char *text)
{
    int fd = open(path, O_WRONLY | O_APPEND);
    CHECK(fd >= 0);
    CHECK(write(fd, text, strlen(text)) == (ssize_t)strlen(text));
    CHECK(close(fd) == 0);
}

static inline void expect_blank(struct terminal *t, int row)
{
    for (int col = 0; col < t->screen.cols; col++) {
        if (t->screen.cell[row][col] != ' ') {
            fprintf(stderr, "wanted blank row %d, got [%s]\n", row, t->screen.cell[row]);
            for (int i = 0; i < t->screen.rows; i++)
                fprintf(stderr, "%d [%s]\n", i, t->screen.cell[i]);
            CHECK(false);
        }
    }
}

/* The helpers below serve test-keys.c. Its tests run in an empty folder of
 * their own, so they name files without a path. */

// Create a file, or replace its text.
static inline void new_file(const char *name, const char *text)
{
    int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    CHECK(fd >= 0);
    CHECK(write(fd, text, strlen(text)) == (ssize_t)strlen(text));
    CHECK(close(fd) == 0);
}

// Open the viewer on a screen of 8 rows by 60 columns. ARGS end in NULL.
#define OPEN(viewer, ...)                                                      \
    start_argv(viewer, (const char *const[]){__VA_ARGS__, NULL}, -1, -1,      \
               "linux", 8, 60, NULL)

// Send keys, wait until the viewer has read them all and waits for more, and
// read what it drew. Not for a lone Esc: send_key it, then wait for its effect.
static inline void press(struct terminal *t, const char *keys)
{
    unsigned long long before = pty_bytes_read(t->child);
    send_key(t, keys);
    settle(t, before, strlen(keys));
}

static inline void show_screen(struct terminal *t)
{
    for (int i = 0; i < t->screen.rows; i++)
        fprintf(stderr, "%d [%s]\n", i, t->screen.cell[i]);
}

// Wait until the bottom row (footer, prompt or message) contains `text`.
static inline void bottom_at(struct terminal *t, const char *text, int line)
{
    const char *row = t->screen.cell[t->screen.rows - 1];
    for (int i = 0; i < 3000 && !strstr(row, text); i++)
        drain(t, 1);
    if (!strstr(row, text)) {
        fprintf(stderr, "wanted the bottom row to contain [%s]\n", text);
        show_screen(t);
        check(false, "bottom row", line);
    }
}
#define bottom(t, text) bottom_at((t), (text), __LINE__)

// Press q and check that the viewer leaves the terminal as it found it.
static inline void quit(struct terminal *t)
{
    send_key(t, "q");
    finish(t, 0, t->screen.rows - 1);
    close_terminal(t);
}

static inline void read_file(const char *name, char *out, size_t cap)
{
    int fd = open(name, O_RDONLY);
    size_t used = 0;
    ssize_t n = 0;
    while (fd >= 0 && used + 1 < cap && (n = read(fd, out + used, cap - 1 - used)) > 0)
        used += (size_t)n;
    CHECK(n >= 0);
    out[used] = '\0';
    if (fd >= 0)
        close(fd);
}

// Run the viewer without a terminal: `input` is piped in, output and errors
// are copied to `out` and `err`. Returns the exit status.
static inline int run_piped(const char *viewer, const char *const args[],
                            const char *input, char *out, size_t out_cap,
                            char *err, size_t err_cap)
{
    char *argv[16] = {(char *)viewer};
    for (int i = 0; args[i]; i++) {
        CHECK(i < 14);
        argv[i + 1] = (char *)args[i];
    }
    new_file(".in", input ? input : "");
    pid_t child = fork();
    CHECK(child >= 0);
    if (child == 0) {
        int in = open(".in", O_RDONLY);
        int o = open(".out", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        int e = open(".err", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (setsid() < 0 || dup2(in, 0) < 0 || dup2(o, 1) < 0 || dup2(e, 2) < 0)
            _exit(126);
        execv(viewer, argv);
        _exit(127);
    }
    int status;
    CHECK(waitpid(child, &status, 0) == child && WIFEXITED(status));
    read_file(".out", out, out_cap);
    read_file(".err", err, err_cap);
    return WEXITSTATUS(status);
}

/* Make index.md and other.md, which link to each other, and a stand-in for
 * xdg-open that only writes the address to opened.txt. No test opens a real
 * link. index.md draws "Index" on row 0; its links, in order, are other.md,
 * http://example.org and #end. */
static inline void link_files(void)
{
    new_file("index.md", "# Index\n\nSee [Other](other.md) here.\n\n"
                         "See [Web](http://example.org) here.\n\n"
                         "See [End](#end) here.\n\n"
                         "One\n\nTwo\n\nThree\n\nFour\n\nFive\n\n"
                         "## End\n\nLast words.\n");
    new_file("other.md", "# Other\n\nBack to [Index](index.md) now.\n");
    char cwd[512], text[1200];
    CHECK(getcwd(cwd, sizeof(cwd)));
    CHECK(snprintf(text, sizeof(text), "#!/bin/sh\nprintf '%%s\\n' \"$1\" > '%s/opened.txt'\n",
                   cwd) < (int)sizeof(text));
    new_file("xdg-open", text);
    CHECK(chmod("xdg-open", 0755) == 0);
    CHECK(snprintf(text, sizeof(text), "%s:/usr/bin:/bin", cwd) < (int)sizeof(text));
    CHECK(setenv("PATH", text, 1) == 0);
}

// Wait until the stand-in for xdg-open has been given `url`.
static inline void opened(struct terminal *t, const char *url)
{
    char text[512] = "";
    for (int i = 0; i < 3000; i++) {
        read_file("opened.txt", text, sizeof(text));
        if (!strncmp(text, url, strlen(url)) && text[strlen(url)] == '\n')
            return;
        drain(t, 1);
    }
    fprintf(stderr, "wanted xdg-open to get [%s], it got [%s]\n", url, text);
    CHECK(false);
}

#endif
