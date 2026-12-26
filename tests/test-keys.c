/* What each key and option does, one small test each. tests/keys.lua lists
 * every key and option and names its test here. "make prove" breaks the viewer
 * once for each and checks that the named test notices.
 *
 *     build/test-keys VIEWER          run every test
 *     build/test-keys VIEWER NAME     run one
 *     build/test-keys --list          print the names
 *
 * Each test runs in its own process and its own empty folder, which is removed
 * afterwards. The helpers are in pty-harness.h. */
#include "pty-harness.h"

#include <limits.h>

/* The viewer starts, shows a file and quits. "make prove" also runs this on
 * every broken viewer: a break must spoil one thing, not the whole program. */
static void test_smoke(const char *viewer)
{
    new_file("a.txt", "one\ntwo\n");
    struct terminal t = OPEN(viewer, "a.txt");
    expect(&t, 0, "one");
    expect(&t, 1, "two");
    quit(&t);
}

/* Example for a key: open a file, press the key, wait for the result. The
 * footer names the link that is chosen. */
static void test_link_tab(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "\t");
    bottom(&t, "http://example.org");
    quit(&t);
}

/* Example for an error: the message appears and the page stays put. */
static void test_colon_unknown(const char *viewer)
{
    new_file("a.txt", "1\n2\n3\n4\n5\n6\n7\n8\n9\n");
    struct terminal t = OPEN(viewer, "a.txt");
    expect(&t, 0, "1");
    press(&t, "j");
    expect(&t, 0, "2");
    press(&t, ":z");
    bottom(&t, "Unknown command");
    CHECK(contains(&t, 0, "2"));
    quit(&t);
}

/* Example for an option without a terminal: exit status, output, errors. */
static void test_option_unknown(const char *viewer)
{
    char out[4096], err[4096];
    const char *args[] = {"--no-such-option", NULL};
    CHECK(run_piped(viewer, args, "text\n", out, sizeof(out), err, sizeof(err)) == 2);
    CHECK(!strcmp(out, ""));
    CHECK(strstr(err, "Usage: tam-view"));
}

/* Shift-Tab chooses the previous link. */
static void test_shift_tab(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "\t");
    bottom(&t, "http://example.org");
    press(&t, "\033[Z");
    bottom(&t, "other.md");
    quit(&t);
}

/* Tab after the last link chooses the first again. */
static void test_tab_wrap(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "\t");
    bottom(&t, "http://example.org");
    press(&t, "\t");
    bottom(&t, "#end");
    press(&t, "\t");
    bottom(&t, "other.md");
    quit(&t);
}

/* Shift-Tab before the first link chooses the last. */
static void test_shift_tab_wrap(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "\033[Z");
    bottom(&t, "#end");
    quit(&t);
}

/* Tab brings a link below the page into view. */
static void test_tab_scroll(const char *viewer)
{
    new_file("far.md", "# Far\n\nFar away.\n");
    new_file("scroll.md", "# Scroll\n\n"
                         "Filler one\n\n"
                         "Filler two\n\n"
                         "Filler three\n\n"
                         "Filler four\n\n"
                         "Filler five\n\n"
                         "Filler six\n\n"
                         "[Far](far.md) here.\n");
    struct terminal t = OPEN(viewer, "scroll.md");
    expect(&t, 0, "Scroll");
    for (int row = 0; row < t.screen.rows; row++)
        CHECK(strstr(t.screen.cell[row], "Far") == NULL);
    press(&t, "\t");
    bottom(&t, "far.md");
    bool seen = false;
    for (int row = 0; row < t.screen.rows; row++)
        seen |= strstr(t.screen.cell[row], "Far") != NULL;
    CHECK(seen);
    quit(&t);
}

/* Tab in a document without links says so. */
static void test_tab_no_links(const char *viewer)
{
    new_file("plain.md", "# Plain\n\nJust text, no links.\n");
    struct terminal t = OPEN(viewer, "plain.md");
    expect(&t, 0, "Plain");
    press(&t, "\t");
    bottom(&t, "No links in document");
    expect(&t, 0, "Plain");
    quit(&t);
}

/* o follows the chosen link. */
static void test_o(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "o");
    expect(&t, 0, "Other");
    quit(&t);
}

/* Enter follows the chosen link. */
static void test_enter_follow(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "\r");
    expect(&t, 0, "Other");
    quit(&t);
}

/* o with no link chosen says so. */
static void test_o_no_link(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "o");
    bottom(&t, "No link highlighted");
    expect(&t, 0, "Index");
    quit(&t);
}

/* Following a #name link goes to that heading. */
static void test_follow_heading(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "\t");
    bottom(&t, "http://example.org");
    press(&t, "\t");
    bottom(&t, "#end");
    press(&t, "\033[C");
    bottom(&t, "L20 ");
    bool seen = false;
    for (int row = 0; row < t.screen.rows; row++)
        seen |= strstr(t.screen.cell[row], "Last words") != NULL;
    CHECK(seen);
    quit(&t);
}

/* Left returns after following a #name link. */
static void test_heading_back(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    press(&t, "\t");
    press(&t, "\t");
    bottom(&t, "#end");
    press(&t, "\033[C");
    bottom(&t, "L20 ");
    press(&t, "\033[D");
    bottom(&t, "#end");
    expect(&t, 0, "See End");
    quit(&t);
}

/* Backspace returns in link history. */
static void test_backspace_back(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    bottom(&t, "other.md");
    press(&t, "o");
    expect(&t, 0, "Other");
    press(&t, "\177");
    expect(&t, 0, "Index");
    quit(&t);
}

/* Backspace with nowhere to return to says so. */
static void test_back_no_history(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\177");
    bottom(&t, "No link history");
    expect(&t, 0, "Index");
    quit(&t);
}

/* Page Up moves the current line with the page. */
static void test_page_up_line(const char *viewer)
{
    link_files();
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Index");
    press(&t, "\t");
    press(&t, "\t");
    press(&t, "\t");
    bottom(&t, "#end");
    expect(&t, 0, "See End");
    press(&t, "\033[5~");
    bottom(&t, "L3 ");
    press(&t, "\033[5~");
    bottom(&t, "L1 ");
    expect(&t, 0, "Index");
    quit(&t);
}

static const struct {
    const char *name;
    void (*run)(const char *viewer);
} TESTS[] = {
    {"smoke", test_smoke},
    {"link_tab", test_link_tab},
    {"colon_unknown", test_colon_unknown},
    {"option_unknown", test_option_unknown},
    {"shift_tab", test_shift_tab},
    {"tab_wrap", test_tab_wrap},
    {"shift_tab_wrap", test_shift_tab_wrap},
    {"tab_scroll", test_tab_scroll},
    {"tab_no_links", test_tab_no_links},
    {"o", test_o},
    {"enter_follow", test_enter_follow},
    {"o_no_link", test_o_no_link},
    {"follow_heading", test_follow_heading},
    {"heading_back", test_heading_back},
    {"backspace_back", test_backspace_back},
    {"back_no_history", test_back_no_history},
    {"page_up_line", test_page_up_line},
    // Add new tests above this line.
};

// Run one test in a new process and folder. Returns whether it passed.
static bool run_test(const char *name, void (*run)(const char *), const char *viewer)
{
    char dir[] = "/tmp/tam-view-keys-XXXXXX";
    CHECK(mkdtemp(dir));
    pid_t child = fork();
    CHECK(child >= 0);
    if (child == 0) {
        CHECK(chdir(dir) == 0);
        alarm(30); // a stuck test ends as a failure
        run(viewer);
        exit(0);
    }
    int status;
    CHECK(waitpid(child, &status, 0) == child);
    remove_tree(dir);
    bool ok = WIFEXITED(status) && WEXITSTATUS(status) == 0;
    if (!ok)
        fprintf(stderr, "FAILED: %s\n", name);
    return ok;
}

int main(int argc, char **argv)
{
    size_t count = sizeof(TESTS) / sizeof(TESTS[0]);
    if (argc == 2 && !strcmp(argv[1], "--list")) {
        for (size_t i = 0; i < count; i++)
            puts(TESTS[i].name);
        return 0;
    }
    char viewer[PATH_MAX];
    if (argc < 2 || argc > 3 || !realpath(argv[1], viewer)) {
        fputs("usage: test-keys VIEWER [NAME] | --list\n", stderr);
        return 2;
    }
    CHECK(unsetenv("NO_COLOR") == 0);
    size_t ran = 0, failed = 0;
    for (size_t i = 0; i < count; i++) {
        if (argc == 3 && strcmp(argv[2], TESTS[i].name))
            continue;
        ran++;
        failed += !run_test(TESTS[i].name, TESTS[i].run, viewer);
    }
    if (!ran) {
        fprintf(stderr, "test-keys: no test is named %s\n", argv[2]);
        return 2;
    }
    if (!failed)
        printf("Keys: %zu ok\n", ran);
    return failed ? 1 : 0;
}
