/* The viewer in a window, drawn into memory: no display is needed. First the
 * same actions run through both faces, which must agree on what the reader
 * is at. Then what only a window has. */
#include "window.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tam_time.h>
#include <unistd.h>

/* tam-atom's hooks for tests: the pointer, as the compositor sends it. */
void atom__test_pointer(atom_widget *root, double x, double y);
void atom__test_button(atom_widget *root, bool pressed);

static int checks, failed;
#define CHECK(c) do { checks++; if (!(c)) { failed++; \
    fprintf(stderr, "test-window.c:%d: %s\n", __LINE__, #c); } } while (0)

static char dir[] = "/tmp/tam-view-window-XXXXXX";

static void put(const char *name, const char *text)
{
    FILE *f = fopen(name, "w");
    if (!f || fputs(text, f) < 0 || fclose(f) != 0)
        exit(2);
}

/* ---- The text face, without its terminal ---- */

static struct view text;

static void text_show(void)
{
    struct view *v = &text;
    while (v->job != JOB_IDLE && view_step(v) == TAM_RENDER_ROW)
        continue;
    struct page *page = &v->current;
    for (int turn = 0; turn < 2; turn++) {
        struct tam_position at = v->top, next;
        *page = (struct page){.valid = true};
        while (page->count < v->height &&
               tam_render_row_h(v->source, at, v->width, v->h_offset, v->chop,
                                NULL, &next) == TAM_RENDER_ROW) {
            page->rows[page->count++] = at;
            at = next;
        }
        page->at_eof = tam_source_byte(v->source, at.byte) == TAM_RENDER_EOF;
        /* The last page is a full one, as the window always shows it. */
        if (turn > 0 || !page->at_eof || page->count == v->height)
            break;
        view_back(v, at, v->height, &v->top);
    }
    v->next = *page;
    if (view_has_attention(v) && page->count > 0) {
        bool in_view = false;
        for (int i = 0; i < page->count; i++)
            in_view |= tam_position_equal(page->rows[i], v->attn);
        if (!in_view) {
            v->attn = tam_position_compare(v->attn, page->rows[0]) < 0
                      ? page->rows[0] : page->rows[page->count - 1];
            view_catch_link(v, 1);
        }
    }
}

static void text_key(tam_key_event_t key)
{
    view_key_begin(&text);
    CHECK(view_key(&text, key) == 0);
    view_key_done(&text);
    text_show();
}

/* ---- The window ---- */

static struct window win;

static void settle(void)
{
    for (int i = 0; i < 200; i++) {
        atom_win_render(win.win);
        tam_loop_iterate(atom_main_loop(), 0);
        if (win.v.job == JOB_IDLE && !win.v.dirty && i > 2)
            return;
    }
}

static struct view_input inputs[8];
static size_t input_count;

static void open_both(const char *const *paths, size_t count, int w, int h, unsigned scale)
{
    const struct view_options opts = {.page_overlap = 2, .color = true};
    input_count = count;
    for (size_t i = 0; i < count; i++)
        inputs[i] = (struct view_input){.path = paths[i], .named = true, .fd = -1};
    inputs[0].fd = open(paths[0], O_RDONLY | O_CLOEXEC);
    if (view_open(&text, inputs, count, opts) < 0)
        exit(2);
    atom_widget *to = atom_win_offscreen(w, h, scale);
    if (!to || window_open(&win, to, inputs, count, opts) < 0) {
        fprintf(stderr, "no window: %s\n", atom_error());
        exit(2);
    }
    settle();
    /* As many lines on the screen as the window has. */
    text.height = win.v.height;
    text.width = win.v.width;
    CHECK(view_start(&text) == 0);
    text_show();
}

static void close_both(void)
{
    view_close(&text);
    window_close(&win);
    close(inputs[0].fd);
}

/* The line at the attention line, or at the top. */
static void line_at(struct view *v, char *out, size_t cap)
{
    const char *line;
    size_t len;
    out[0] = '\0';
    if (view_current_line(v, &line, &len))
        snprintf(out, cap, "%.*s", (int)len, line);
}

static const char *link_of(struct view *v)
{
    const struct tam_render_links *links = view_links(v);
    return links && v->focused_link >= 0 ? links->items[v->focused_link].url : "";
}

/* Both say the same. In prose a terminal breaks lines and a window's line is
 * a paragraph, so there one starts with, or holds, the other. */
static void agree(const char *what)
{
    char a[4096], b[4096];
    line_at(&text, a, sizeof(a));
    line_at(&win.v, b, sizeof(b));
    checks++;
    const char *ma = text.message ? text.message : "";
    const char *mb = win.v.message ? win.v.message : "";
    /* A terminal also shows the address of a link. */
    bool same = strstr(b, a) || (view_has_attention(&text) && strchr(a, '('));
    if (strcmp(text.label, win.v.label) != 0 || !same ||
        strcmp(link_of(&text), link_of(&win.v)) != 0 || strcmp(ma, mb) != 0 ||
        text.quit != win.v.quit || text.prompt != win.v.prompt ||
        text.count != win.v.count || text.history_count != win.v.history_count ||
        view_has_attention(&text) != view_has_attention(&win.v) ||
        text.search.highlight != win.v.search.highlight ||
        text.following != win.v.following || text.chop != win.v.chop) {
        failed++;
        fprintf(stderr, "after %s they differ:\n  text   %s | %s | %s | %s\n"
                "  window %s | %s | %s | %s\n", what, text.label, a,
                link_of(&text), ma, win.v.label, b, link_of(&win.v), mb);
    }
}

static void press(const char *name)
{
    tam_key_event_t key;
    if (!tam_key_name_parse(name, &key))
        exit(2);
    window_key(&win, &key);
    settle();
}

/* Keys to both, by name and separated by spaces. "=" enters text. */
static void both(const char *keys)
{
    char all[256];
    snprintf(all, sizeof(all), "%s", keys);
    for (char *name = strtok(all, " "); name; name = strtok(NULL, " ")) {
        tam_key_event_t key;
        if (!tam_key_name_parse(name, &key))
            exit(2);
        text_key(key);
        press(name);
        char what[300];
        snprintf(what, sizeof(what), "%s in \"%s\"", name, keys);
        agree(what);
    }
}

/* Answer what a key asked for, in both. */
static void type(const char *line)
{
    if (text.ask_label) {
        text.ask_label = NULL;
        CHECK(view_ask_text(&text, line) == 0);
        text_show();
    }
    CHECK(atom_find_bar_is_open(win.bar));
    atom_find_bar_open(win.bar, "", line, false);
    window_answer(&win, line);
    settle();
}

static void find(const char *how, const char *what)
{
    tam_key_event_t key;
    tam_key_name_parse(how, &key);
    text_key(key);
    press(how);
    CHECK(win.asking != PROMPT_NONE && win.v.prompt == PROMPT_NONE);
    type(what);
    agree(what);
}

static void go_to_line(const char *line)
{
    view_ask(&text, PROMPT_GO_TO_LINE, "Line number", "Go");
    window_action(&win, "go-to-line");
    settle();
    type(line);
    agree(line);
}

static const char *status(void)
{
    static char all[1200];
    snprintf(all, sizeof(all), "%s | %s", atom_status_left_get(win.status),
             atom_status_right_get(win.status));
    return all;
}

static const char *top_line(void)
{
    static char line[4096];
    size_t n = 0;
    for (off_t at = win.v.next.rows[0].byte; n + 1 < sizeof(line); at++) {
        int b = tam_source_byte(win.v.source, at);
        if (b < 0 || b == '\n')
            break;
        line[n++] = (char)b;
    }
    line[n] = '\0';
    return line;
}

static void same_actions(unsigned scale, int width)
{
    const char *const paths[] = {"lines.txt", "doc.md", "page.html", "wide.c"};
    open_both(paths, 4, width, 500, scale);
    agree("opening");
    CHECK(win.v.height > 5 && win.v.height < 60);

    /* Plain text: one row for each line, so every place is the same. */
    both("Down j j Up k PageDown Space PageUp b d u d d End Up End Home");
    both("m a PageDown m b ' a ' b ' ' 3 5 Escape C C S S");
    go_to_line("50");
    go_to_line("0");
    CHECK(atom_find_bar_is_open(win.bar)); /* a bad line is asked for again */
    atom_find_bar_close(win.bar);
    go_to_line("99999");
    both("Home");
    find("/", "7$");
    both("n n N n Escape");
    find("?", "line 1");
    both("n N");
    find("Ctrl+F", "no such text");
    find("/", "(");
    CHECK(strstr(status(), "Invalid pattern") != NULL);
    atom_find_bar_close(win.bar);
    both("F Escape");

    /* Files and the marks in them. */
    both("m x : n : p : 3 : x Home : x : n");

    /* Markdown: lines, links, and back. */
    CHECK(view_has_attention(&win.v));
    both("Tab Tab Tab Shift+Tab Home Tab Enter Backspace Home");
    both("Home Tab Tab o Escape");
    CHECK(!win.v.pending_external);
    both("Home");
    find("/", "needle is");
    both("n N Home End Home");
    both("R Down Down Home R Tab");
    /* A link to another file, and back. */
    both("Home Tab Tab Tab Enter Left");

    /* HTML, and code that is wider than the window. */
    both(": n Tab : n Down S S Home ' x");
    both(": q");
    CHECK(win.over);
    close_both();
}

/* ---- Only a window ---- */

/* The widest line of a table, in characters. */
static int widest_table_row(void)
{
    const struct file_entry *f = &win.v.files[win.v.file_index];
    int widest = 0;
    for (size_t i = 0; i < f->rendered_blocks.count; i++) {
        const struct tam_render_block *b = &f->rendered_blocks.items[i];
        int width = 0;
        for (off_t at = b->start; b->kind == TAM_RENDER_BLOCK_TABLE && at < b->end; at++) {
            int c = tam_source_byte(win.v.source, at);
            if (c == '\n')
                width = 0;
            else if ((c & 0xc0) != 0x80 && ++width > widest)
                widest = width;
        }
    }
    return widest;
}

static void window_only(void)
{
    const char *const paths[] = {"doc.md", "lines.txt"};
    open_both(paths, 2, 700, 420, 120);

    /* The status and the title. */
    CHECK(strstr(status(), "Commands") && strstr(status(), "Line 1 of "));
    press("Tab");
    CHECK(strstr(status(), "#needles") != NULL);

    /* Tables fit, from the first frame on. */
    CHECK(widest_table_row() == atom_reader_columns(win.reader));

    /* Another size keeps the text in view, also below a table, whose lines
     * change with the width. */
    window_key(&win, &(tam_key_event_t){.type = TAM_KEY_END});
    settle();
    press("Home");
    press("/");
    window_action(&win, "cancel");
    atom_find_bar_close(win.bar);
    win.asking = PROMPT_NONE;
    press("/");
    type("Below the table");
    char before[256];
    snprintf(before, sizeof(before), "%s", top_line());
    CHECK(strstr(before, "Below the table") != NULL);
    int columns = win.v.width;
    for (int i = 0; i < 5; i++)
        press("Ctrl+=");
    CHECK(win.v.width < columns && atom_reader_zoom_get(win.reader) == 150);
    CHECK(!strcmp(top_line(), before) && strstr(status(), "150%"));
    CHECK(widest_table_row() == atom_reader_columns(win.reader));
    for (int i = 0; i < 9; i++)
        press("Ctrl+-");
    CHECK(win.v.width > columns && !strcmp(top_line(), before));
    char line[4096];
    line_at(&win.v, line, sizeof(line));
    CHECK(!strcmp(line, before));
    press("Ctrl+0");
    CHECK(atom_reader_zoom_get(win.reader) == 100 && !strcmp(top_line(), before));

    /* Scrolling by hand moves the attention line along, and keys go on from
     * there. */
    press("Home");
    off_t second = win.v.next.rows[3].byte;
    atom_reader_top_set(win.reader, second);
    press("Down");
    CHECK(win.v.top.byte == second && win.v.attn.byte >= second);

    /* Rows of headings and text differ in height: a page repeats two rows,
     * and the way up does not skip any. */
    press("Home");
    while (!win.v.current.at_eof) {
        struct page seen = win.v.current;
        press("PageDown");
        CHECK(win.v.current.rows[0].byte <= seen.rows[seen.count - 1].byte);
        CHECK(win.v.top.byte > seen.rows[0].byte);
    }
    while (win.v.top.byte > 0) {
        struct page seen = win.v.current;
        press("PageUp");
        CHECK(win.v.current.rows[win.v.current.count - 1].byte >= seen.rows[0].byte);
        CHECK(win.v.top.byte < seen.rows[0].byte);
    }
    /* Down keeps the whole attention line in view all the way. */
    for (int i = 0; i < 400; i++) {
        off_t was = win.v.attn.byte;
        ssize_t link = win.v.focused_link;
        press("Down");
        bool seen = false;
        for (int k = 0; k < win.v.current.count; k++)
            seen |= win.v.current.rows[k].byte == win.v.attn.byte;
        CHECK(seen && win.v.attn.byte >= was);
        if (win.v.attn.byte == was && win.v.focused_link == link)
            break;
    }
    CHECK(win.v.current.at_eof);

    /* Prose has nothing at the side, so Left still goes back. */
    press("Shift+Right");
    CHECK(win.v.h_offset == 0);

    /* Copying needs a compositor, so here it only reports. Escape drops the
     * selection first. */
    atom_reader_selection_set(win.reader, 2, 9);
    press("Escape");
    CHECK(!atom_reader_selection_get(win.reader, &(off_t){0}, &(off_t){0}));
    press("Ctrl+C");
    CHECK(win.v.message && strstr(win.v.message, "current line"));

    /* The guide and the commands are one list. Pausing does nothing. */
    press("g");
    press("Ctrl+P");
    CHECK(!win.v.pause && !win.over);
    close_both();
}

/* Until the file is read again, which happens at most four times a second. */
static void await_look(void)
{
    int64_t looked = win.looked;
    for (int i = 0; i < 20 && win.looked == looked; i++)
        tam_loop_iterate(atom_main_loop(), 1000);
    settle();
}

/* A file that changes while it is open. */
static void changes(void)
{
    char longer[8192] = "new first line\n";
    for (int i = 1; i <= 100; i++)
        snprintf(longer + strlen(longer), sizeof(longer) - strlen(longer), "line %d\n", i);
    put("grow.txt", longer + strlen("new first line\n"));
    CHECK(symlink("grow.txt", "link.txt") == 0);
    const char *const paths[] = {"link.txt"};
    open_both(paths, 1, 700, 420, 120);
    go_to_line("30");
    CHECK(!strcmp(top_line(), "line 30") && win.timer == 0);

    /* Written anew by another program, behind the link. */
    put("grow.new", longer);
    CHECK(rename("grow.new", "grow.txt") == 0);
    await_look();
    CHECK(!strcmp(top_line(), "line 30") && strstr(status(), "of 101"));

    /* The end stays in view as the file grows. */
    press("End");
    CHECK(win.v.current.at_eof);
    FILE *f = fopen("grow.txt", "a");
    CHECK(f && fputs("the newest line\n", f) >= 0 && fclose(f) == 0);
    await_look();
    CHECK(win.v.current.at_eof && strstr(status(), "of 102"));

    /* A busy writer does not keep it busy. */
    int64_t start = tam_monotonic_ms(), looked = win.looked;
    int looks = 0;
    f = fopen("grow.txt", "a");
    while (f && tam_monotonic_ms() < start + 700) {
        fputs("and another\n", f);
        fflush(f);
        tam_loop_iterate(atom_main_loop(), 1);
        looks += win.looked != looked;
        looked = win.looked;
    }
    CHECK(f && fclose(f) == 0 && looks >= 2 && looks <= 4);
    await_look();
    CHECK(win.v.current.at_eof);

    /* Gone, and back. */
    CHECK(rename("grow.txt", "grow.old") == 0);
    await_look();
    CHECK(strstr(status(), "unavailable") != NULL);
    CHECK(rename("grow.old", "grow.txt") == 0);
    await_look();
    CHECK(strstr(status(), "unavailable") == NULL);
    close_both();
    unlink("link.txt");
    unlink("grow.txt");
}

/* Text that arrives through a pipe, plain and rendered. */
static void pipes(void)
{
    static const struct { const char *first, *rest, *title; } cases[] = {
        {"plain one\nplain tw", "o\nlast\n", "plain two"},
        {"# Title\n\nSome te", "xt\n\nlast\n", "Some text"},
    };
    for (size_t i = 0; i < 2; i++) {
        int fd[2];
        if (pipe(fd) < 0)
            exit(2);
        const struct view_input in = {.path = "standard input", .fd = fd[0]};
        const struct view_options opts = {.page_overlap = 2, .color = true};
        CHECK(window_open(&win, atom_win_offscreen(600, 400, 120), &in, 1, opts) == 0);
        settle();
        CHECK(strstr(status(), "Waiting for input") != NULL);
        const char *part = cases[i].first;
        CHECK(write(fd[1], part, strlen(part)) == (ssize_t)strlen(part));
        tam_loop_iterate(atom_main_loop(), 1000);
        settle();
        CHECK(win.v.next.count >= 2);
        part = cases[i].rest;
        CHECK(write(fd[1], part, strlen(part)) == (ssize_t)strlen(part));
        close(fd[1]);
        for (int k = 0; k < 3; k++) {
            tam_loop_iterate(atom_main_loop(), 100);
            settle();
        }
        CHECK(win.v.files[0].source.eof && win.input_fd == -1);
        CHECK(strstr(status(), "Commands") && win.v.current.at_eof);
        press("/");
        type(cases[i].title);
        CHECK(win.v.search.hit >= 0);
        window_close(&win);
        close(fd[0]);
    }
}

/* Opened from a menu, with no file: it asks for one. */
static void no_file(void)
{
    const struct view_options opts = {.page_overlap = 2, .color = true, .ask_file = true};
    const struct view_input in = {.path = "No file",
                                  .fd = open("/tmp", O_TMPFILE | O_RDWR | O_CLOEXEC, 0600)};
    CHECK(in.fd >= 0);
    CHECK(window_open(&win, atom_win_offscreen(700, 420, 120), &in, 1, opts) == 0);
    settle();
    CHECK(atom_find_bar_is_open(win.bar) && win.asking == PROMPT_OPEN_FILE);
    window_answer(&win, "absent.txt");
    settle();
    CHECK(strstr(status(), "No such file") && win.v.no_file && win.v.file_count == 1);
    press("Down");
    CHECK(strstr(status(), "No file is open") != NULL);
    press("Ctrl+O");
    window_answer(&win, "doc.md");
    settle();
    CHECK(!win.v.no_file && !strcmp(win.v.label, "doc.md"));
    CHECK(!strcmp(top_line(), "A document") && !atom_find_bar_is_open(win.bar));
    window_close(&win);
    close(in.fd);
}

/* A file larger than the reader keeps in mind, and one that is empty. */
/* The header names the program and the file, and its X closes. */
static void header(void)
{
    static const char *const paths[] = {"lines.txt", "other.md"};
    open_both(paths, 2, 700, 400, 120);
    settle();
    CHECK(strcmp(atom_win_header_subject_get(win.header), "lines.txt (1 of 2)") == 0);
    struct atom_rect g = atom_geometry(atom_win_header_close_get(win.header));
    CHECK(!win.over);
    atom__test_pointer(win.win, g.x + g.w / 2, g.y + g.h / 2);
    atom__test_button(win.win, true);
    atom__test_button(win.win, false);
    settle();
    CHECK(win.over);
    close_both();
}

static void sizes(void)
{
    FILE *f = fopen("big.log", "w");
    if (!f)
        exit(2);
    for (int i = 1; i <= 400000; i++)
        fprintf(f, "entry %d of a large log\n", i);
    fclose(f);
    put("empty.txt", "");
    const char *const paths[] = {"big.log", "empty.txt"};
    open_both(paths, 2, 700, 420, 120);
    CHECK(strstr(status(), "| 0%") != NULL);
    both("End");
    CHECK(strstr(status(), "| End") && win.v.current.at_eof);
    both("Home");
    find("/", "entry 390000 ");
    CHECK(strstr(status(), "| 97%") != NULL);
    both(": n Down PageDown End Home");
    CHECK(strstr(status(), "Line 0 of 0") != NULL);
    close_both();
    unlink("big.log");
    unlink("empty.txt");
}

int main(void)
{
    if (!mkdtemp(dir) || chdir(dir) < 0 || atom_init() < 0)
        return 2;
    char lines[4096] = "";
    for (int i = 1; i <= 200; i++)
        snprintf(lines + strlen(lines), sizeof(lines) - strlen(lines), "line %d\n", i);
    put("lines.txt", lines);
    put("other.md", "# The other page\n\nIts text.\n");
    put("doc.md",
        "# A document\n\nIt opens with a paragraph that is long enough to wrap, "
        "with a link to [the needles](#needles), and one to [the web](https://example.org/) "
        "with some words after it.\n\nThere is also [the other page](other.md).\n\n"
        "- one\n- two\n  - deeper\n\n> A quote of some words.\n\n"
        "```c\nint main(void)\n{\n\treturn 0;\n}\n```\n\n"
        "| Name | What it is |\n|---|---|\n"
        "| tables | They stay in a fixed-width font, and their cells wrap when the window is narrow |\n"
        "| rules | They are as wide as the text of the window, whatever that is just then |\n\n"
        "---\n\nBelow the table there is more.\n\n## Needles\n\n"
        "The first needle is here.\n\nThe second needle is here.\n\n"
        "### Three\n\nMore.\n\n### Four\n\nMore.\n\n### Five\n\nMore.\n\n"
        "### Six\n\nMore.\n\n### Seven\n\nMore.\n\n### Eight\n\n- a\n- b\n- c\n- d\n- e\n- f\n- g\n- h\n"
        "- i\n- j\n- k\n- l\n- m\n- n\n- o\n- p\n- q\n- r\n- s\n- t\n- u\n- v\n\n"
        "The last words.\n");
    put("page.html", "<h1>A page</h1><p>Its <a href=\"#x\">link</a></p>"
                     "<h2 id=x>Section</h2><p>Words</p>");
    put("wide.c", "int a;\n"
        "/* a comment that goes on and on and on and on and on and on and on and on and on "
        "and on and on and on and on and on and on and on and on and on and on and on */\n"
        "int b;\n");

    same_actions(120, 700);
    same_actions(180, 900);
    window_only();
    changes();
    pipes();
    no_file();
    header();
    sizes();

    static const char *const made[] = {"lines.txt", "other.md", "doc.md", "page.html", "wide.c"};
    for (size_t i = 0; i < sizeof(made) / sizeof(made[0]); i++)
        unlink(made[i]);
    if (chdir("/") == 0)
        rmdir(dir);
    atom_shutdown();
    printf("Window: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
