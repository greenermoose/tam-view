#include "view.h"
#include "interface.h"

#include <tam_ui.h>
#include <tam_uni.h>
#include <tam.h>
#if TAM_VERSION_MAJOR == 0 && (TAM_VERSION_MINOR < 61 || \
    (TAM_VERSION_MINOR == 61 && TAM_VERSION_PATCH < 1))
#error "tam-view needs libtam 0.61.1 or later"
#endif

#include <errno.h>
#include <fcntl.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static void usage(FILE *out)
{
    fputs("Usage: tam-view [--gui|--tui] [-r|--raw] [-R|--render] [-E|--quit-at-eof] [--overlap N] [--no-watch] [--ascii] [--color[=WHEN]|--no-color] [--hyperlinks[=WHEN]|--no-hyperlinks] [--] [FILE|- ...]\n"
          "View files or piped input. Markup renders by default; the final page stays visible.\n"
          "Typed in tam-last, it opens a window. Use --tui for text in the terminal, --gui for a\n"
          "window anywhere, or set tam-view = tui in ~/.config/tamlinux/interface.ini.\n"
          "Use --overlap N or --overlap=N to repeat N displayed rows when paging (default 2).\n"
          "Without a file, --gui and --tui ask which one to open.\n"
          "Press g for keybindings guide, or q to quit. Use --binds to list active keys.\n", out);
}

static int copy(int fd)
{
    char buf[TAM_SOURCE_BLOCK];
    for (;;) {
        ssize_t count = read(fd, buf, sizeof(buf));
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            return count < 0 ? -1 : 0;
        if (tam_write_all(STDOUT_FILENO, buf, (size_t)count) < 0)
            return -1;
    }
}

static int diagnostic(const char *context)
{
    int error = errno;
    char safe[513];
    tam_render_label(safe, sizeof(safe), 512, context);
    fprintf(stderr, "tam-view: %s: %s\n", safe, strerror(error));
    return 1;
}

/* Whether text is being sent to us, as opposed to a keyboard or nothing. */
static bool input_given(void)
{
    struct stat st;
    return fstat(STDIN_FILENO, &st) == 0 && !S_ISCHR(st.st_mode);
}

static int open_input(const char *path, const char **label_out)
{
    if (!path) {
        // No file yet: a blank page, and the viewer asks for one.
        if (label_out)
            *label_out = "No file";
        return memfd_create("tam-view", MFD_CLOEXEC);
    }
    if (!strcmp(path, "-")) {
        if (isatty(STDIN_FILENO)) {
            usage(stderr);
            return -2;
        }
        if (label_out)
            *label_out = "standard input";
        return STDIN_FILENO;
    }
    int fd = tam_source_open_file(path);
    if (fd < 0)
        return -1;
    if (label_out)
        *label_out = path;
    return fd;
}

static int render_non_interactive(struct tam_source *s, const char *label,
                                  bool named, const struct view_options *opts,
                                  bool force_render, bool *handled_error)
{
    *handled_error = false;
    while (s->spool && !s->eof && s->size < 1024) {
        if (tam_source_pump(s) < 0)
            return -1;
    }
    if (s->spool && !s->eof && s->size >= 4 &&
        tam_source_byte(s, 0) == 'P' && tam_source_byte(s, 1) == 'K' &&
        tam_source_byte(s, 2) == 3 && tam_source_byte(s, 3) == 4) {
        while (!s->eof && s->size < 65536) {
            if (tam_source_pump(s) < 0)
                return -1;
        }
    }
    enum view_doc_kind doc_kind = view_doc_detect(label, s);
    if (doc_kind != VIEW_DOC_NONE) {
        char *md = NULL;
        size_t md_len = 0;
        char msg[320];
        enum view_doc_status st = view_doc_extract(doc_kind, label, s, named,
                                                   &md, &md_len,
                                                   msg, sizeof(msg));
        if (st == VIEW_DOC_EMPTY) {
            size_t mlen = strlen(msg);
            if (tam_write_all(STDOUT_FILENO, msg, mlen) < 0 ||
                tam_write_all(STDOUT_FILENO, "\n", 1) < 0)
                return -1;
            return 0;
        }
        if (st != VIEW_DOC_OK) {
            char safe[513];
            tam_render_label(safe, sizeof(safe), 512, label);
            fprintf(stderr, "tam-view: %s: %s\n", safe, msg);
            *handled_error = true;
            return -1;
        }
        struct tam_source rendered;
        struct tam_render_styles styles = {0};
        struct tam_render_links links = {0};
        int rc = view_doc_render_buffer(md, md_len, true, 80, opts->ascii,
                                        &rendered,
                                        opts->color ? &styles : NULL,
                                        opts->hyperlinks ? &links : NULL,
                                        NULL, NULL);
        free(md);
        if (rc == 0) {
            rc = tam_render_dump_styled(&rendered, 80,
                                        opts->color ? &styles : NULL,
                                        opts->hyperlinks ? &links : NULL,
                                        opts->linux_vt, opts->hyperlinks);
            tam_source_close(&rendered);
        }
        int err = errno;
        tam_render_styles_free(&styles);
        tam_render_links_free(&links);
        errno = err;
        return rc;
    }

    struct tam_source rendered;
    struct tam_render_styles styles = {0};
    struct tam_render_links links = {0};
    int rc = tam_render_source(s, label, 80, opts->ascii, force_render,
                               &rendered,
                               opts->color ? &styles : NULL,
                               opts->hyperlinks ? &links : NULL,
                               NULL);
    if (rc == 0) {
        rc = tam_render_dump_styled(&rendered, 80,
                                    opts->color ? &styles : NULL,
                                    opts->hyperlinks ? &links : NULL,
                                    opts->linux_vt, opts->hyperlinks);
        tam_source_close(&rendered);
    } else if (!force_render && errno == EINVAL) {
        rc = tam_render_dump(s, 80);
    }
    int err = errno;
    tam_render_styles_free(&styles);
    tam_render_links_free(&links);
    errno = err;
    return rc;
}

/* The exit status, or VIEW_NO_WINDOW to use text instead. */
static int show_window(struct view_input *inputs, size_t count,
                       struct view_options opts, bool terminal)
{
    struct view_input first = inputs[0];
    int fd = open_input(first.path, &first.path);
    if (fd == -2)
        return 2;
    if (fd < 0)
        return diagnostic(first.path);
    struct view_input asked = inputs[0];
    inputs[0].path = first.path;
    inputs[0].fd = fd;
    opts.color = opts.color_mode != VIEW_COLOR_NEVER;
    opts.ascii = false;
    opts.linux_vt = false;
    char why[256] = "";
    int result = view_window(inputs, count, opts, why, sizeof(why));
    int error = errno;
    if (fd != STDIN_FILENO)
        close(fd);
    inputs[0] = asked;
    if (result == VIEW_NO_WINDOW) {
        fprintf(stderr, "tam-view: cannot open a window: %s\n",
                why[0] ? why : "no display");
        return terminal ? VIEW_NO_WINDOW : 1;
    }
    errno = error;
    return result < 0 ? diagnostic(first.path) : result;
}

int main(int argc, char **argv)
{
    struct view_input *inputs = calloc((size_t)(argc > 1 ? argc : 1),
                                       sizeof(*inputs));
    if (!inputs)
        return diagnostic("memory");

    size_t file_count = 0;
    bool options = true;
    struct view_options opts = {.page_overlap = 2};
    tam_ui_t ask = TAM_UI_AUTO;
    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];
        if (options && !strcmp(arg, "--")) {
            options = false;
        } else if (options && tam_ui_option(arg, &ask)) {
            continue;
        } else if (options && (!strcmp(arg, "--raw") || !strcmp(arg, "-r"))) {
            opts.mode = VIEW_MODE_RAW;
        } else if (options && (!strcmp(arg, "--render") || !strcmp(arg, "-R"))) {
            opts.mode = VIEW_MODE_RENDER;
        } else if (options && (!strcmp(arg, "--quit-at-eof") || !strcmp(arg, "-E"))) {
            opts.quit_at_eof = true;
        } else if (options && !strcmp(arg, "--no-quit-at-eof")) {
            opts.quit_at_eof = false;
        } else if (options && !strcmp(arg, "--no-watch")) {
            opts.no_watch = true;
        } else if (options && (!strcmp(arg, "--overlap") ||
                               !strncmp(arg, "--overlap=", 10))) {
            const char *value = arg[9] == '=' ? arg + 10
                              : i + 1 < argc ? argv[++i] : "";
            uint64_t overlap = 0;
            if (tam_parse_u64(value, strlen(value), 10, 0, &overlap) != 0 ||
                overlap > SIZE_MAX) {
                fputs("tam-view: --overlap needs a nonnegative integer\n", stderr);
                free(inputs);
                return 2;
            }
            opts.page_overlap = overlap;
        } else if (options && !strcmp(arg, "--ascii")) {
            opts.ascii = true;
        } else if (options && (!strcmp(arg, "--color") ||
                               !strcmp(arg, "--color=always"))) {
            opts.color_mode = VIEW_COLOR_ALWAYS;
        } else if (options && !strcmp(arg, "--color=auto")) {
            opts.color_mode = VIEW_COLOR_AUTO;
        } else if (options && (!strcmp(arg, "--no-color") ||
                               !strcmp(arg, "--color=never"))) {
            opts.color_mode = VIEW_COLOR_NEVER;
        } else if (options && (!strcmp(arg, "--hyperlinks") ||
                               !strcmp(arg, "--hyperlinks=always"))) {
            opts.hyperlinks_mode = VIEW_HYPERLINKS_ALWAYS;
        } else if (options && !strcmp(arg, "--hyperlinks=auto")) {
            opts.hyperlinks_mode = VIEW_HYPERLINKS_AUTO;
        } else if (options && (!strcmp(arg, "--no-hyperlinks") ||
                               !strcmp(arg, "--hyperlinks=never"))) {
            opts.hyperlinks_mode = VIEW_HYPERLINKS_NEVER;
        } else if (options && !strcmp(arg, "--help")) {
            free(inputs);
            usage(stdout);
            return 0;
        } else if (options && !strcmp(arg, "--binds")) {
            free(inputs);
            return view_print_binds(stdout) < 0 ? diagnostic("bindings") : 0;
        } else if (options && !strcmp(arg, "--version")) {
            free(inputs);
            puts("tam-view " VIEW_VERSION);
            return 0;
        } else if (options && arg[0] == '-' && arg[1]) {
            free(inputs);
            usage(stderr);
            return 2;
        } else {
            inputs[file_count++] = (struct view_input){
                .path = arg, .fd = -1, .named = strcmp(arg, "-") != 0
            };
        }
    }
    if (file_count == 0) {
        // A menu starts it with --gui or --tui and no file.
        opts.ask_file = ask != TAM_UI_AUTO && !input_given() &&
                        (ask == TAM_UI_GUI || isatty(STDOUT_FILENO));
        inputs[file_count++] = (struct view_input){
            .path = opts.ask_file ? NULL : "-", .fd = -1};
    }

    tam_locale_init();
    const char *term = getenv("TERM");
    const char *no_color = getenv("NO_COLOR");
    bool env_no_color = no_color && no_color[0] != '\0';
    bool is_dumb = !term || !strcmp(term, "dumb");
    if (term && !strcmp(term, "linux")) {
        opts.ascii = true;
        opts.linux_vt = true;
    }

    // -E is for a page left in the terminal, so it does not open a window.
    char problem[256] = "";
    const tam_ui_where_t where = {
        .program = "tam-view",
        .ask = ask == TAM_UI_AUTO && opts.quit_at_eof ? TAM_UI_TUI : ask,
        .in_tty = isatty(STDIN_FILENO) != 0,
        .out_tty = isatty(STDOUT_FILENO) != 0
    };
    tam_ui_t ui = tam_ui_choose(&where, NULL, problem, sizeof(problem));
    if (problem[0])
        fprintf(stderr, "tam-view: %s\n", problem);
    if (ui == TAM_UI_GUI) {
        int result = show_window(inputs, file_count, opts, where.out_tty);
        if (result != VIEW_NO_WINDOW) {
            free(inputs);
            return result;
        }
    }

    if (!isatty(STDOUT_FILENO)) {
        opts.color = (opts.color_mode == VIEW_COLOR_ALWAYS);
        opts.hyperlinks = (opts.hyperlinks_mode == VIEW_HYPERLINKS_ALWAYS);
        int status = 0;
        for (size_t i = 0; i < file_count; i++) {
            const char *label = inputs[i].path;
            int fd = open_input(inputs[i].path, &label);
            if (fd == -2) {
                status = 2;
                break;
            }
            if (fd < 0) {
                status = diagnostic(label);
                break;
            }
            if (opts.mode == VIEW_MODE_RENDER) {
                struct tam_source s;
                if (tam_source_open(&s, fd) < 0) {
                    int err = errno;
                    if (fd != STDIN_FILENO)
                        close(fd);
                    errno = err;
                    status = diagnostic(label);
                    break;
                }
                bool handled_error = false;
                int rc = render_non_interactive(&s, label, inputs[i].named,
                                                &opts, true, &handled_error);
                int err = errno;
                tam_source_close(&s);
                if (fd != STDIN_FILENO)
                    close(fd);
                if (rc < 0) {
                    errno = err;
                    status = handled_error ? 1 : diagnostic(label);
                    break;
                }
            } else if (copy(fd) < 0) {
                int err = errno;
                if (fd != STDIN_FILENO)
                    close(fd);
                errno = err;
                status = diagnostic(label);
                break;
            } else if (fd != STDIN_FILENO) {
                close(fd);
            }
        }
        free(inputs);
        return status;
    }

    const char *first_label = inputs[0].path;
    int input = open_input(inputs[0].path, &first_label);
    if (input == -2) {
        free(inputs);
        return 2;
    }
    if (input < 0) {
        free(inputs);
        return diagnostic(first_label);
    }
    inputs[0].path = first_label;
    inputs[0].fd = input;

    int tty = !is_dumb ? open("/dev/tty", O_RDWR | O_CLOEXEC) : -1;
    int result = 0;
    if (tty >= 0) {
        opts.color = opts.color_mode == VIEW_COLOR_ALWAYS ? true
                   : opts.color_mode == VIEW_COLOR_NEVER  ? false
                                                          : (!env_no_color && !is_dumb);
        opts.hyperlinks = opts.hyperlinks_mode == VIEW_HYPERLINKS_ALWAYS ? true
                        : opts.hyperlinks_mode == VIEW_HYPERLINKS_NEVER  ? false
                                                                         : (opts.color && !opts.linux_vt && !is_dumb);
        result = view_interactive(inputs, file_count, tty, opts);
        close(tty);
    } else {
        opts.color = (opts.color_mode == VIEW_COLOR_ALWAYS);
        opts.hyperlinks = (opts.hyperlinks_mode == VIEW_HYPERLINKS_ALWAYS);
        for (size_t i = 0; i < file_count; i++) {
            int fd = i == 0 ? input : open_input(inputs[i].path, &first_label);
            if (fd < 0) {
                result = -1;
                first_label = inputs[i].path;
                break;
            }
            struct tam_source s;
            if (tam_source_open(&s, fd) < 0) {
                int err = errno;
                if (fd != STDIN_FILENO && fd != input)
                    close(fd);
                errno = err;
                result = -1;
                first_label = inputs[i].path;
                break;
            }
            bool handled_error = false;
            if (opts.mode != VIEW_MODE_RAW) {
                const char *lbl = i == 0 ? first_label : inputs[i].path;
                result = render_non_interactive(&s, lbl, inputs[i].named,
                                                &opts,
                                                opts.mode == VIEW_MODE_RENDER,
                                                &handled_error);
            } else {
                result = tam_render_dump(&s, 80);
            }
            int err = errno;
            tam_source_close(&s);
            if (fd != STDIN_FILENO && fd != input)
                close(fd);
            errno = err;
            if (result < 0) {
                if (handled_error) {
                    if (input != STDIN_FILENO)
                        close(input);
                    free(inputs);
                    return 1;
                }
                first_label = inputs[i].path;
                break;
            }
        }
    }

    int error = errno;
    if (input != STDIN_FILENO)
        close(input);
    free(inputs);
    errno = error;
    return result < 0 ? diagnostic(first_label) : result;
}
