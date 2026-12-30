/* The core without a screen. It links with neither libtam-tui nor tam-atom,
 * so a call to either breaks the build of this test. The front end here only
 * lists the rows that a page would show. */
#include "core.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int checks, failed;
#define CHECK(c) do { checks++; if (!(c)) { failed++; \
    fprintf(stderr, "test-core.c:%d: %s\n", __LINE__, #c); } } while (0)

static char dir[] = "/tmp/tam-view-core-XXXXXX";

static void put(const char *name, const char *text)
{
    FILE *f = fopen(name, "w");
    if (!f || fputs(text, f) < 0 || fclose(f) != 0)
        exit(2);
}

/* Finish the work at hand and show the page. */
static void show(struct view *v)
{
    while (v->job != JOB_IDLE && view_step(v) == TAM_RENDER_ROW)
        continue;
    struct page *page = &v->current;
    struct tam_position at = v->top;
    page->count = 0;
    page->valid = true;
    page->at_eof = false;
    while (page->count < v->height) {
        struct tam_position next;
        if (tam_render_row_h(v->source, at, v->width, v->h_offset, v->chop,
                             NULL, &next) != TAM_RENDER_ROW) {
            page->at_eof = true;
            break;
        }
        page->rows[page->count++] = at;
        at = next;
    }
    if (tam_source_byte(v->source, at.byte) == TAM_RENDER_EOF)
        page->at_eof = true;
    v->next = *page;
    if (view_watching(v))
        view_capture(v);
    v->keep_top = false;
}

static void key(struct view *v, const char *name)
{
    tam_key_event_t k;
    CHECK(tam_key_name_parse(name, &k));
    view_key_begin(v);
    CHECK(view_key(v, k) == 0);
    view_key_done(v);
    show(v);
}

/* The first row on the page. */
static const char *top(struct view *v)
{
    static char row[1024];
    struct tam_position next;
    row[0] = '\0';
    tam_render_row_h(v->source, v->top, v->width, v->h_offset, v->chop, row, &next);
    return row;
}

static void open_view(struct view *v, const char *const *paths, size_t count)
{
    struct view_input in[4];
    for (size_t i = 0; i < count; i++)
        in[i] = (struct view_input){.path = paths[i], .named = true,
                                    .fd = i ? -1 : open(paths[i], O_RDONLY | O_CLOEXEC)};
    const struct view_options opts = {.page_overlap = 2, .color = true};
    if (view_open(v, in, count, opts) < 0)
        exit(2);
    v->height = 10;
    v->width = 40;
    CHECK(view_start(v) == 0);
    show(v);
}

int main(void)
{
    if (!mkdtemp(dir) || chdir(dir) < 0)
        return 2;
    char lines[4096] = "";
    for (int i = 1; i <= 100; i++)
        snprintf(lines + strlen(lines), sizeof(lines) - strlen(lines), "line %d\n", i);
    put("a.txt", lines);
    put("b.md", "# Top\n\nSee [the end](#end) or [web](https://example.org/).\n\n"
                "one\n\ntwo\n\nthree\n\nfour\n\nfive\n\nsix\n\n## End\n\nlast\n");
    const char *const paths[] = {"a.txt", "b.md"};
    struct view v;
    open_view(&v, paths, 2);

    /* Moving, by lines and pages. */
    CHECK(!strcmp(top(&v), "line 1") && v.current.count == 10);
    key(&v, "Down");
    CHECK(!strcmp(top(&v), "line 2"));
    key(&v, "PageDown");
    CHECK(!strcmp(top(&v), "line 10"));
    key(&v, "PageUp");
    CHECK(!strcmp(top(&v), "line 2"));
    key(&v, "End");
    CHECK(!strcmp(top(&v), "line 91") && v.current.at_eof);
    key(&v, "Home");
    CHECK(!strcmp(top(&v), "line 1"));

    /* Marks, a count, and going to a line. */
    key(&v, "m");
    key(&v, "a");
    CHECK(view_ask(&v, PROMPT_GO_TO_LINE, "Line", "Go") == 0 && v.ask_label);
    CHECK(view_ask_text(&v, "50") == 0);
    show(&v);
    CHECK(!strcmp(top(&v), "line 50") && v.prompt == PROMPT_NONE);
    key(&v, "'");
    key(&v, "a");
    CHECK(!strcmp(top(&v), "line 1"));

    /* Search asks for its text, wraps nowhere, and reports. */
    v.ask_label = NULL;
    key(&v, "/");
    CHECK(v.prompt == PROMPT_FIND_FORWARD && !strcmp(v.ask_submit, "Find"));
    CHECK(view_ask_text(&v, "7$") == 0);
    show(&v);
    CHECK(!strcmp(top(&v), "line 7"));
    key(&v, "n");
    CHECK(!strcmp(top(&v), "line 17"));
    key(&v, "N");
    CHECK(!strcmp(top(&v), "line 7"));
    const char *text;
    size_t len;
    CHECK(view_current_line(&v, &text, &len) && len == 6 && !memcmp(text, "line 7", 6));

    /* The status gives the file and the place. */
    v.message = NULL;
    view_status(&v, TAM_RENDER_ROW);
    CHECK(strstr(v.status_left, "(file 1 of 2) a") && strstr(v.status_left, "7-16/100"));

    /* The next file, rendered, with links that lead within it and back. */
    key(&v, ":");
    key(&v, "n");
    CHECK(v.file_index == 1 && view_has_attention(&v) && !strcmp(top(&v), "Top"));
    key(&v, "Tab");
    CHECK(v.focused_link == 0);
    key(&v, "Enter");
    CHECK(!strcmp(top(&v), "End"));
    key(&v, "Backspace");
    CHECK(!strcmp(top(&v), "Top"));

    /* A web address takes two presses, with nothing in between. */
    CHECK(v.focused_link == 0);
    key(&v, "Tab");
    CHECK(v.focused_link == 1);
    key(&v, "o");
    CHECK(v.pending_external && v.message && strstr(v.message, "Press again") != NULL);
    key(&v, "Up");
    CHECK(!v.pending_external);

    /* Pause and quit are for the front end to do. */
    key(&v, "Ctrl+P");
    CHECK(v.pause && !v.quit);
    key(&v, "q");
    CHECK(v.quit);
    view_close(&v);

    /* A file that grows, and one written anew, keep the place. */
    open_view(&v, paths, 1);
    CHECK(view_ask(&v, PROMPT_GO_TO_LINE, "Line", "Go") == 0 && view_ask_text(&v, "30") == 0);
    show(&v);
    char longer[4200] = "new first line\n";
    strcat(longer, lines);
    put("a.new", longer);
    CHECK(rename("a.new", "a.txt") == 0);
    CHECK(view_watch(&v, false) == 0);
    show(&v);
    CHECK(!strcmp(top(&v), "line 30"));
    v.width = 4;
    CHECK(view_resized(&v) == 0 && !strcmp(top(&v), "line"));
    view_close(&v);

    unlink("a.txt");
    unlink("b.md");
    if (chdir("/") == 0)
        rmdir(dir);
    printf("Core: %d checks, %d failed\n", checks, failed);
    return failed != 0;
}
