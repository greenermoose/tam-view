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

#include <sys/socket.h>
#include <sys/un.h>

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

static void test_reload_keys(const char *viewer)
{
    char dir[PATH_MAX];
    CHECK(getcwd(dir, sizeof(dir)));
    CHECK(setenv("XDG_CONFIG_HOME", dir, 1) == 0);
    CHECK(setenv("XDG_RUNTIME_DIR", dir, 1) == 0);
    CHECK(mkdir("tamlinux", 0700) == 0);
    CHECK(mkdir("tamlinux/keys", 0700) == 0);
    new_file("a.txt", "one\ntwo\nthree\nfour\nfive\nsix\nseven\neight\n"
                      "nine\nten\neleven\ntwelve\n");
    struct terminal t = OPEN(viewer, "a.txt");
    expect(&t, 0, "one");
    press(&t, "j");
    expect(&t, 0, "two");
    new_file("tamlinux/keys/tam-view.keys", "bind tam-view F6 quit\n"
                                            "bind tam-view F6 reload-keys\n");
    new_file("tamlinux/keys-reload/tam-view", "");
    bottom(&t, "Keys reloaded");
    CHECK(contains(&t, 0, "two"));
    new_file("tamlinux/keys/tam-view.keys", "incorrect\n");
    press(&t, "\033[17~"); /* F6 reloads instead of quitting. */
    bottom(&t, "tam-view.keys:1");
    CHECK(unlink("tamlinux/keys/tam-view.keys") == 0);
    press(&t, "\033[17~"); /* The failed reload left F6 bound to reload-keys. */
    bottom(&t, "Keys reloaded");
    press(&t, "k");
    expect(&t, 0, "one");
    press(&t, "\005reload\r");
    bottom(&t, "Keys reloaded");
    CHECK(contains(&t, 0, "one"));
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

/* True when text shows on any row of the screen. */
static bool shows(struct terminal *t, const char *text)
{
    for (int row = 0; row < t->screen.rows; row++)
        if (strstr(t->screen.cell[row], text) != NULL)
            return true;
    return false;
}

static void wait_shows(struct terminal *t, const char *text);

static void wait_hidden(struct terminal *t, const char *text);

static struct terminal open_doc(const char *viewer)
{
    new_file("doc.txt", "one\ntwo\nthree\nfour\nfive\nsix\nseven\n"
                        "eight needle\nnine\nten\neleven\ntwelve\n");
    struct terminal t = OPEN(viewer, "doc.txt");
    expect(&t, 0, "one");
    return t;
}

static struct terminal open_help(const char *viewer, const char *key)
{
    struct terminal t = open_doc(viewer);
    press(&t, key);
    wait_shows(&t, "- Guide -");
    return t;
}

static void test_guidance(const char *viewer)
{
    struct terminal t = open_help(viewer, "g");
    press(&t, "g");
    wait_hidden(&t, "- Guide -");
    expect(&t, 0, "one");
    quit(&t);
}

static void test_help_h(const char *viewer)
{
    struct terminal t = open_help(viewer, "h");
    send_key(&t, "\033");
    wait_hidden(&t, "- Guide -");
    expect(&t, 0, "one");
    quit(&t);
}

static void test_help_ctrl_g(const char *viewer)
{
    struct terminal t = open_help(viewer, "\007");
    press(&t, "\007");
    wait_hidden(&t, "- Guide -");
    quit(&t);
}

static void test_help_navigation(const char *viewer)
{
    struct terminal t = open_help(viewer, "g");
    const char *first = "g              Guide";
    wait_shows(&t, first);
    press(&t, "\033[B");
    wait_hidden(&t, first);
    press(&t, "\033[A");
    wait_shows(&t, first);
    press(&t, "\033[6~");
    wait_hidden(&t, first);
    press(&t, "\033[5~");
    wait_shows(&t, first);
    press(&t, "\033[F");
    wait_hidden(&t, first);
    press(&t, "\033[H");
    wait_shows(&t, first);
    press(&t, "q");
    wait_hidden(&t, "- Guide -");
    quit(&t);
}

/* A backward search reverses direction from the current position. */
static void test_search_missing_back(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "jj");
    expect(&t, 0, "three");
    press(&t, "?missing\r");
    bottom(&t, "Pattern not found");
    expect(&t, 0, "three");
    quit(&t);
}

static void test_n_no_search(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "n");
    bottom(&t, "No previous search");
    press(&t, "j");
    expect(&t, 0, "two");
    CHECK(!shows(&t, "No previous search"));
    press(&t, "N");
    bottom(&t, "No previous search");
    quit(&t);
}

/* Backspace removes one character before the search is submitted. */
static void test_search_backspace(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    CHECK(!shows(&t, "eight needle"));
    press(&t, "/needlex\177\r");
    wait_shows(&t, "eight needle");
    quit(&t);
}

static void test_search_backspace_utf8(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    CHECK(!shows(&t, "eight needle"));
    press(&t, "/needle\xc2\x85\177\r");
    wait_shows(&t, "eight needle");
    quit(&t);
}

static void test_search_esc(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "j");
    expect(&t, 0, "two");
    press(&t, "/eight");
    bottom(&t, "eight");
    send_key(&t, "\033");
    bottom(&t, "doc.txt");
    CHECK(!strstr(t.screen.cell[t.screen.rows - 1], "eight"));
    expect(&t, 0, "two");
    quit(&t);
}

static void test_search_guidance(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "\006need");
    bottom(&t, "need");
    press(&t, "\007");
    wait_shows(&t, "- Guide -");
    press(&t, "\007");
    bottom(&t, "need");
    press(&t, "le\r");
    wait_shows(&t, "eight needle");
    quit(&t);
}

/* '<a-z> goes to a mark set in another file, and switches file. */
static void test_mark_file(const char *viewer)
{
    new_file("a.txt", "a one\na two\na three\na four\na five\na six\n"
                      "a seven\na eight\na nine\na ten\na eleven\n"
                      "a twelve\n");
    new_file("b.txt", "b one\nb two\nb three\n");
    struct terminal t = OPEN(viewer, "a.txt", "b.txt");
    expect(&t, 0, "a one");
    press(&t, "j");
    press(&t, "j");
    expect(&t, 0, "a three");
    press(&t, "ma");
    press(&t, ":n");
    expect(&t, 0, "b one");
    press(&t, "'a");
    bottom(&t, "a.txt");
    expect(&t, 0, "a three");
    quit(&t);
}

/* Lowercase and uppercase mark names remember different positions. */
static void test_mark_case(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "j");
    expect(&t, 0, "two");
    press(&t, "ma");
    press(&t, "j");
    expect(&t, 0, "three");
    press(&t, "mA");
    press(&t, "j");
    expect(&t, 0, "four");
    press(&t, "'a");
    expect(&t, 0, "two");
    press(&t, "'A");
    expect(&t, 0, "three");
    quit(&t);
}

/* m then a key that is no mark letter says the mark is not valid. */
static void test_mark_bad(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "m");
    bottom(&t, "mark: ");
    press(&t, "1");
    bottom(&t, "Invalid mark");
    expect(&t, 0, "one");
    quit(&t);
}

/* ' then a key that is no mark letter says the mark is not valid. */
static void test_goto_bad(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "'");
    bottom(&t, "goto mark: ");
    press(&t, "1");
    bottom(&t, "Invalid mark");
    expect(&t, 0, "one");
    quit(&t);
}

/* '<a-z> for a mark that was never set says so. */
static void test_goto_unset(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "'");
    bottom(&t, "goto mark: ");
    press(&t, "b");
    bottom(&t, "Mark not set");
    expect(&t, 0, "one");
    quit(&t);
}

/* Esc after m cancels with no message: the footer is back, the page
 * stays, and the mark was never set. */
static void test_mark_esc(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "j");
    expect(&t, 0, "two");
    press(&t, "m");
    bottom(&t, "mark: ");
    send_key(&t, "\033");
    bottom(&t, "doc.txt");
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "Invalid mark") == NULL);
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "mark: ") == NULL);
    expect(&t, 0, "two");
    press(&t, "j");
    expect(&t, 0, "three");
    press(&t, "'a");
    bottom(&t, "Mark not set");
    expect(&t, 0, "three");
    quit(&t);
}

/* Three plain files with words of their own, opened together. Row 0 and
 * the footer both name the current file. */
static struct terminal open_three(const char *viewer)
{
    new_file("a.txt", "alpha one\nalpha two\nalpha three\nalpha four\n"
                      "alpha five\nalpha six\nalpha seven\nalpha eight\n"
                      "alpha nine\nalpha ten\nalpha eleven\nalpha twelve\n");
    new_file("b.txt", "beta one\nbeta two\nbeta three\nbeta four\n"
                      "beta five\nbeta six\nbeta seven\nbeta eight\n"
                      "beta nine\nbeta ten\nbeta eleven\nbeta twelve\n");
    new_file("c.txt", "gamma one\ngamma two\ngamma three\ngamma four\n"
                      "gamma five\ngamma six\ngamma seven\ngamma eight\n"
                      "gamma nine\ngamma ten\ngamma eleven\ngamma twelve\n");
    struct terminal t = OPEN(viewer, "a.txt", "b.txt", "c.txt");
    expect(&t, 0, "alpha one");
    bottom(&t, "(file 1 of 3)");
    return t;
}

/* N:n goes N files forward: 2:n from the first file lands on the third,
 * past the second. */
static void test_count_next(const char *viewer)
{
    struct terminal t = open_three(viewer);
    press(&t, "2:n");
    expect(&t, 0, "gamma one");
    bottom(&t, "(file 3 of 3)");
    CHECK(!shows(&t, "beta one"));
    quit(&t);
}

/* Esc discards the count, so :n goes to the second file. */
static void test_esc_count(const char *viewer)
{
    struct terminal t = open_three(viewer);
    press(&t, "2");
    expect(&t, t.screen.rows - 1, "2 ");
    send_key(&t, "\033");
    bottom(&t, "(file 1 of 3)");
    press(&t, ":n");
    expect(&t, 0, "beta one");
    bottom(&t, "(file 2 of 3)");
    quit(&t);
}

/* N:p goes N files back: 2:p from the third file lands on the first. */
static void test_count_previous(const char *viewer)
{
    struct terminal t = open_three(viewer);
    press(&t, ":n");
    expect(&t, 0, "beta one");
    press(&t, ":n");
    expect(&t, 0, "gamma one");
    press(&t, "2:p");
    expect(&t, 0, "alpha one");
    bottom(&t, "(file 1 of 3)");
    CHECK(!shows(&t, "beta one"));
    quit(&t);
}

/* :p before the first file says so and the page stays put. */
static void test_no_previous_file(const char *viewer)
{
    struct terminal t = open_three(viewer);
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "No previous file") == NULL);
    press(&t, ":p");
    bottom(&t, "No previous file");
    expect(&t, 0, "alpha one");
    quit(&t);
}

/* N:x with no file N says so and the page stays put. */
static void test_no_such_file(const char *viewer)
{
    struct terminal t = open_three(viewer);
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "No such file") == NULL);
    press(&t, "9:x");
    bottom(&t, "No such file");
    expect(&t, 0, "alpha one");
    quit(&t);
}

/* :f with only one file shows its name alone in the message. */
static void test_file_name_one(const char *viewer)
{
    new_file("only.txt", "only one\nonly two\nonly three\nonly four\n"
                         "only five\nonly six\nonly seven\nonly eight\n"
                         "only nine\nonly ten\nonly eleven\nonly twelve\n");
    struct terminal t = OPEN(viewer, "only.txt");
    expect(&t, 0, "only one");
    bottom(&t, " v" VIEW_VERSION);
    press(&t, ":f");
    int row = t.screen.rows - 1;
    expect(&t, row, "only.txt");
    const char *after_name = t.screen.cell[row] + strlen("only.txt");
    CHECK(strspn(after_name, " ") == strlen(after_name));
    expect(&t, 0, "only one");
    quit(&t);
}

/* :q quits and leaves the terminal as it found it, like plain q. */
static void test_colon_q(const char *viewer)
{
    struct terminal t = open_three(viewer);
    send_key(&t, ":q");
    finish(&t, 0, t.screen.rows - 1);
    close_terminal(&t);
}

/* Esc after : cancels with no message: the footer is back, the page did
 * not move, and the next key works as a plain key again. */
static void test_colon_esc(const char *viewer)
{
    struct terminal t = open_three(viewer);
    press(&t, "j");
    expect(&t, 0, "alpha two");
    press(&t, ":");
    bottom(&t, ":");
    send_key(&t, "\033");
    bottom(&t, "(file 1 of 3)");
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "Unknown command") == NULL);
    expect(&t, 0, "alpha two");
    press(&t, "j");
    expect(&t, 0, "alpha three");
    quit(&t);
}

/* Enter with no link chosen moves one line down, like j. */
static void test_enter_line(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "\r");
    expect(&t, 0, "two");
    quit(&t);
}

/* End shows the last page: the final line comes into view. */
static void test_end(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    CHECK(!shows(&t, "twelve"));
    press(&t, "\033[F");
    CHECK(shows(&t, "twelve"));
    CHECK(!contains(&t, 0, "one"));
    quit(&t);
}

/* Home goes back to the start of the file. */
static void test_home(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "j");
    press(&t, "j");
    expect(&t, 0, "three");
    press(&t, "\033[H");
    expect(&t, 0, "one");
    quit(&t);
}

/* < goes back to the start of the file, like Home. */
static void test_less_than(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    press(&t, "j");
    press(&t, "j");
    expect(&t, 0, "three");
    press(&t, "<");
    expect(&t, 0, "one");
    quit(&t);
}

/* Typing a number shows it on the bottom row before it is used. */
static void test_count_shown(const char *viewer)
{
    struct terminal t = open_doc(viewer);
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "42") == NULL);
    press(&t, "42");
    bottom(&t, "42");
    quit(&t);
}

/* One long digit line and short lines after it, for scrolling tests. */
static struct terminal open_long(const char *viewer)
{
    new_file("long.txt",
             "0123456789" "0123456789" "0123456789" "0123456789"
             "0123456789" "0123456789" "0123456789" "0123456789" "\n"
             "second line here\n"
             "third line here\n"
             "fourth line here\n");
    struct terminal t = OPEN(viewer, "long.txt");
    expect(&t, 0, "0123456789");
    return t;
}

/* 5 Right scrolls five columns, not the usual half screen width:
 * the row then starts at the sixth digit. */
static void test_count_right(const char *viewer)
{
    struct terminal t = open_long(viewer);
    press(&t, "5");
    press(&t, "\033[C");
    expect(&t, 0, "5678901234");
    quit(&t);
}

/* Wait until text shows on some row, or no longer does. A rendered
 * page can paint in more than one frame, so an instant check after
 * opening or pressing a key can look too early. */
static void wait_shows(struct terminal *t, const char *text)
{
    for (int i = 0; i < 3000 && !shows(t, text); i++)
        drain(t, 1);
    CHECK(shows(t, text));
}

static void wait_hidden(struct terminal *t, const char *text)
{
    for (int i = 0; i < 3000 && shows(t, text); i++)
        drain(t, 1);
    CHECK(!shows(t, text));
}

/* A rendered page whose link line is too long for the screen and
 * wraps: "tailmark" shows on the wrapped second row. Scrolling
 * right by half the width (30 columns on this screen) shifts every
 * row, so the mark scrolls out of view. */
static struct terminal open_long_link(const char *viewer)
{
    new_file("other.md", "# Other\n\nOther words here.\n");
    new_file("index.md", "# Title\n\n"
             "See [Other](other.md) here and then quite a lot of other words "
             "0123456789ABCDEFGHIJ tailmark end.\n\n"
             "One\n\nTwo\n\nThree\n\nFour\n");
    struct terminal t = OPEN(viewer, "index.md");
    expect(&t, 0, "Title");
    wait_shows(&t, "tailmark");
    press(&t, "\t");
    bottom(&t, "other.md");
    return t;
}

/* Shift-Right scrolls right even though a link is chosen: the mark
 * scrolls out of view, the page stays on index.md, and the linked
 * page ("Other words here") never shows. */
static void test_shift_right(const char *viewer)
{
    struct terminal t = open_long_link(viewer);
    press(&t, "\033[1;2C");
    wait_hidden(&t, "tailmark");
    CHECK(!shows(&t, "Other words here"));
    bottom(&t, "index.md");
    quit(&t);
}

/* Shift-Left scrolls left and never goes back in link history:
 * at the left edge it must not say there is nowhere to return to,
 * and after scrolling right it brings the scrolled-off text back. */
static void test_shift_left(const char *viewer)
{
    struct terminal t = open_long_link(viewer);
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "No link history") == NULL);
    press(&t, "\033[1;2D");
    CHECK(strstr(t.screen.cell[t.screen.rows - 1], "No link history") == NULL);
    expect(&t, 0, "Title");
    press(&t, "\033[1;2C");
    wait_hidden(&t, "tailmark");
    press(&t, "\033[1;2D");
    wait_shows(&t, "tailmark");
    quit(&t);
}

/* S twice restores wrapping: the first S chops the long line, the
 * second brings its wrapped second row back under the first. */
static void test_s_again(const char *viewer)
{
    struct terminal t = open_long(viewer);
    CHECK(contains(&t, 1, "0123456789"));
    press(&t, "S");
    bottom(&t, "Chop long lines");
    expect(&t, 1, "second line here");
    press(&t, "S");
    bottom(&t, "Wrap long lines");
    CHECK(contains(&t, 1, "0123456789"));
    quit(&t);
}

static void test_copy(const char *viewer)
{
    new_file("doc.txt", "one\ntwo\nthree\n");
    struct terminal t = start_sized(viewer, "doc.txt", NULL, -1, -1,
                                   "xterm", 8, 60, NULL);
    expect(&t, 0, "one");
    press(&t, "\003");
    bottom(&t, "Copied current line");
    CHECK(t.screen.osc52_count == 1 && !strcmp(t.screen.osc_buf, "52;c;b25l"));
    expect(&t, 0, "one");
    quit(&t);
}

static void test_open_file(const char *viewer)
{
    new_file("tam-open",
             "#!/bin/sh\n"
             "[ \"$#\" = 2 ] && [ \"$1\" = -- ] && [ -t 0 ] &&"
             " [ \"$TAM_OPEN_HOLD\" = 1 ] || exit 61\n"
             "printf '%s\\n' \"$2\" >> opened\n"
             "[ \"$2\" != missing ] || exit 42\n");
    CHECK(chmod("tam-open", 0700) == 0);
    CHECK(setenv("PATH", ".", 1) == 0);

    int stream[2];
    CHECK(pipe(stream) == 0);
    const char *const args[] = {"--ascii", "-", NULL};
    struct terminal t = start_argv(viewer, args, stream[0], stream[1],
                                   "xterm", 8, 60, NULL);
    close(stream[0]);
    const char rows[] = "one\ntwo\nthree\nfour\nfive\nsix\nseven\neight\nnine\n";
    CHECK(write(stream[1], rows, sizeof(rows) - 1) == (ssize_t)sizeof(rows) - 1);
    expect(&t, 0, "one");
    press(&t, "j");
    expect(&t, 0, "two");

    press(&t, "\017");
    bottom(&t, "Open file");
    press(&t, "-name with spaces\r");
    CHECK(access("opened", F_OK) == 0);
    expect(&t, 0, "two");
    CHECK(t.screen.mouse_on && t.screen.paste_on);
    press(&t, "\017missing\r");
    bottom(&t, "status 42");
    expect(&t, 0, "two");
    CHECK(unlink("tam-open") == 0);
    press(&t, "\017absent-tool\r");
    bottom(&t, "tam-open is not installed");

    FILE *opened = fopen("opened", "r");
    char path[64];
    CHECK(opened && fgets(path, sizeof(path), opened));
    CHECK(!strcmp(path, "-name with spaces\n"));
    CHECK(fgets(path, sizeof(path), opened) && !strcmp(path, "missing\n"));
    CHECK(fgets(path, sizeof(path), opened) == NULL);
    CHECK(fclose(opened) == 0);
    quit(&t);
    CHECK(!t.screen.mouse_on && !t.screen.paste_on && !t.screen.cursor_hidden);
    close(stream[1]);
}

static void click_text(struct terminal *t, const char *label)
{
    for (int row = 0; row < t->screen.rows; row++) {
        const char *text = t->screen.cell[row];
        const char *found = strstr(text, label);
        if (found) {
            char mouse[30];
            snprintf(mouse, sizeof(mouse), "\033[<0;%d;%dM",
                     (int)(found - text) + 1, row + 1);
            press(t, mouse);
            return;
        }
    }
    CHECK(false);
}

static void test_mouse_controls(const char *viewer)
{
    new_file("guide.txt", "one\ntwo\nthree\nfour\nfive\nsix\nseven\n"
                         "eight\nnine\nten\neleven\ntwelve\n");
    const char *const args[] = {"--ascii", "guide.txt", NULL};
    struct terminal t = start_argv(viewer, args, -1, -1, "xterm", 8, 60, NULL);
    bottom(&t, "g Guide");
    CHECK(t.screen.mouse_on);
    click_text(&t, "g Guide");
    wait_shows(&t, "- Guide -");
    send_key(&t, "\033");
    wait_hidden(&t, "- Guide -");
    press(&t, "\033[<65;6;3M");
    expect(&t, 0, "four");
    press(&t, "\033[<64;6;3M");
    expect(&t, 0, "one");

    press(&t, "\005Go to Line");
    wait_shows(&t, "Go to Line");
    click_text(&t, "> Go to Line");
    bottom(&t, "Line number");
    press(&t, "4");
    click_text(&t, "Enter Go");
    expect(&t, 0, "four");

    press(&t, "\017");
    bottom(&t, "Esc Cancel");
    click_text(&t, "Esc Cancel");
    bottom(&t, "guide.txt");
    expect(&t, 0, "four");
    quit(&t);
}

/* Esc stops a search that is still running on an open pipe: the
 * "Searching" message becomes "Canceled" and the page stays put.
 * The Ctrl-C twin is in tests/test-pty.c ("Searching"). */
static void test_esc_search(const char *viewer)
{
    int stream[2];
    CHECK(pipe(stream) == 0);
    struct terminal t = start(viewer, NULL, stream[0], stream[1]);
    close(stream[0]);
    started(&t, viewer);
    const char chunk[] = "alpha\nbeta\ngamma\ndelta\n";
    CHECK(write(stream[1], chunk, sizeof(chunk) - 1) ==
          (ssize_t)sizeof(chunk) - 1);
    expect(&t, 2, "gamma");
    send_key(&t, "/later\r");
    expect(&t, 3, "Searching");
    send_key(&t, "\033");
    expect(&t, 3, "Canceled");
    CHECK(contains(&t, 0, "alpha"));
    send_key(&t, "q");
    finish(&t, 0, 3);
    close(stream[1]);
    close_terminal(&t);
}

/* Esc stops following a growing pipe, like Ctrl-C in
 * tests/test-pty.c: the bottom row says follow stopped. */
static void test_esc_follow(const char *viewer)
{
    int stream[2];
    CHECK(pipe(stream) == 0);
    struct terminal t = start(viewer, "-", stream[0], stream[1]);
    close(stream[0]);
    started(&t, viewer);
    expect_blank(&t, 3);
    const char initial[] = "log1\nlog2\nlog3\nlog4\n";
    CHECK(write(stream[1], initial, sizeof(initial) - 1) ==
          (ssize_t)sizeof(initial) - 1);
    expect(&t, 2, "log3");
    send_key(&t, "F");
    expect(&t, 2, "log4");
    CHECK(write(stream[1], "log5\n", 5) == 5);
    expect(&t, 2, "log5");
    send_key(&t, "\033");
    expect(&t, 3, "Follow stopped");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close(stream[1]);
    close_terminal(&t);
}

/* Run the viewer with redirected output, with a known TERM and no
 * NO_COLOR, and show its error output if it fails. */
static int piped_render(const char *viewer, const char *const args[],
                        char *out, size_t cap)
{
    char err[4096];
    CHECK(setenv("TERM", "xterm", 1) == 0);
    CHECK(unsetenv("NO_COLOR") == 0);
    int status = run_piped(viewer, args, "", out, cap, err, sizeof(err));
    if (status != 0)
        fprintf(stderr, "viewer said: %s", err);
    return status;
}

/* Run the viewer with a terminal on stdin and stdout but no file, and
 * copy its error output to `err`. Returns the exit status. */
static int run_tty_no_file(const char *viewer, char *err, size_t cap)
{
    char *argv[] = {(char *)viewer, NULL};
    int master = posix_openpt(O_RDWR | O_NOCTTY | O_CLOEXEC);
    CHECK(master >= 0);
    CHECK(grantpt(master) == 0 && unlockpt(master) == 0);
    const char *slave_name = ptsname(master);
    CHECK(slave_name);
    int slave = open(slave_name, O_RDWR | O_NOCTTY | O_CLOEXEC);
    CHECK(slave >= 0);
    pid_t child = fork();
    CHECK(child >= 0);
    if (child == 0) {
        int efd = open(".err", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        CHECK(setsid() >= 0 && ioctl(slave, TIOCSCTTY, 0) == 0);
        CHECK(dup2(slave, STDIN_FILENO) >= 0 &&
              dup2(slave, STDOUT_FILENO) >= 0 && efd >= 0 &&
              dup2(efd, STDERR_FILENO) >= 0);
        CHECK(setenv("TERM", "linux", 1) == 0);
        execv(viewer, argv);
        _exit(127);
    }
    close(slave);
    int status;
    CHECK(waitpid(child, &status, 0) == child && WIFEXITED(status));
    close(master);
    read_file(".err", err, cap);
    return WEXITSTATUS(status);
}

/* --quit-at-eof returns at the end of the file by itself, like -E. */
static void test_opt_quit_at_eof(const char *viewer)
{
    new_file("a.txt", "first\nsecond\nthird\n");
    struct terminal t = OPEN(viewer, "--quit-at-eof", "a.txt");
    finish(&t, 0, 7);
    CHECK(contains(&t, 0, "first") && contains(&t, 2, "third"));
    close_terminal(&t);
}

/* --no-quit-at-eof after -E waits at the end of the file for q. */
static void test_opt_no_quit_at_eof(const char *viewer)
{
    new_file("a.txt", "first\nsecond\nthird\n");
    struct terminal t = OPEN(viewer, "-E", "--no-quit-at-eof", "a.txt");
    bottom(&t, "End of file");
    quit(&t);
}

/* --color=always colors rendered output that is not a terminal. */
static void test_opt_color_always(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSome **bold** text.\n");
    const char *args[] = {"-R", "--ascii", "--color=always", "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "Heading"));
    CHECK(strstr(out, "\033["));
}

/* --color=auto after --color turns color back off when piped. */
static void test_opt_color_auto(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSome **bold** text.\n");
    const char *args[] = {"-R", "--ascii", "--color", "--color=auto",
                          "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "Heading"));
    CHECK(!strstr(out, "\033"));
}

/* --no-color shows a rendered page on a terminal with no color at all. */
static void test_opt_no_color(const char *viewer)
{
    new_file("a.md", "# Heading\n\nSome **bold** text.\n");
    struct terminal t = start_argv(viewer,
                                   (const char *const[]){"-R", "--ascii",
                                                          "--no-color",
                                                          "a.md", NULL},
                                   -1, -1, "xterm", 8, 60, NULL);
    expect(&t, 0, "Heading");
    CHECK(t.screen.sgr_count == 0);
    quit(&t);
}

/* --color=never overrides earlier color on redirected output. */
static void test_opt_color_never(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSome **bold** text.\n");
    const char *args[] = {"-R", "--ascii", "--color=always",
                          "--color=never", "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "Heading"));
    CHECK(!strstr(out, "\033"));
}

/* --hyperlinks=always emits OSC 8 links when output is not a terminal. */
static void test_opt_hyperlinks_always(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSee [item](https://example.org).\n");
    const char *args[] = {"-R", "--ascii", "--hyperlinks=always",
                          "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "\033]8;;https://example.org\033\\"));
}

/* --hyperlinks=auto after --hyperlinks turns links off when piped. */
static void test_opt_hyperlinks_auto(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSee [item](https://example.org).\n");
    const char *args[] = {"-R", "--ascii", "--hyperlinks",
                          "--hyperlinks=auto", "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "item"));
    CHECK(!strstr(out, "\033]8;;"));
}

/* --no-hyperlinks after --hyperlinks turns links off when piped. */
static void test_opt_no_hyperlinks(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSee [item](https://example.org).\n");
    const char *args[] = {"-R", "--ascii", "--hyperlinks",
                          "--no-hyperlinks", "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "item"));
    CHECK(!strstr(out, "\033]8;;"));
}

/* --hyperlinks=never overrides earlier OSC 8 links on redirected output. */
static void test_opt_hyperlinks_never(const char *viewer)
{
    char out[8192];
    new_file("a.md", "# Heading\n\nSee [item](https://example.org).\n");
    const char *args[] = {"-R", "--ascii", "--hyperlinks=always",
                          "--hyperlinks=never",
                          "a.md", NULL};
    CHECK(piped_render(viewer, args, out, sizeof(out)) == 0);
    CHECK(strstr(out, "item"));
    CHECK(!strstr(out, "\033]8;;"));
}

/* No file and no pipe: usage as an error, with exit status 2. */
static void test_no_file_no_pipe(const char *viewer)
{
    char err[4096];
    CHECK(run_tty_no_file(viewer, err, sizeof(err)) == 2);
    CHECK(strstr(err, "Usage: tam-view"));
}

/* TERM=dumb prints the text and stops: no pager, no footer, no keys. */
static void test_term_dumb(const char *viewer)
{
    new_file("a.txt", "one\ntwo\nthree\n");
    struct terminal t = start_argv(viewer,
                                   (const char *const[]){"a.txt", NULL},
                                   -1, -1, "dumb", 8, 60, NULL);
    expect(&t, 0, "one");
    expect(&t, 1, "two");
    expect(&t, 2, "three");
    expect_blank(&t, 7);
    finish(&t, 0, 3);
    close_terminal(&t);
}

/* Text or a window. A desktop that never answers stands in for the real one:
 * the viewer tries it, says so, and uses text. */
static void still_desktop(void)
{
    char dir[PATH_MAX];
    struct sockaddr_un at = {.sun_family = AF_UNIX};
    CHECK(getcwd(dir, sizeof(dir)));
    CHECK((size_t)snprintf(at.sun_path, sizeof(at.sun_path), "%.80s/desktop", dir) <
          sizeof(at.sun_path));
    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    CHECK(fd >= 0 && bind(fd, (struct sockaddr *)&at, sizeof(at)) == 0);
    close(fd);
    CHECK(setenv("WAYLAND_DISPLAY", at.sun_path, 1) == 0);
    CHECK(setenv("TERM_PROGRAM", "tam-last", 1) == 0);
    CHECK(setenv("XDG_CONFIG_HOME", dir, 1) == 0);
    CHECK(unsetenv("TAM_UI") == 0 && unsetenv("SSH_CONNECTION") == 0);
    new_file("a.txt", "one\ntwo\n");
}

/* Open a.txt as text, and say whether a window was tried first. */
static bool window_tried(const char *viewer, const char *option)
{
    int keep = dup(STDERR_FILENO);
    int err = open("said.txt", O_RDWR | O_CREAT | O_TRUNC, 0600);
    CHECK(keep >= 0 && err >= 0 && dup2(err, STDERR_FILENO) >= 0);
    const char *with[] = {option ? option : "a.txt", option ? "a.txt" : NULL, NULL};
    struct terminal t = start_argv(viewer, with, -1, -1, "tam-last", 8, 60, NULL);
    CHECK(dup2(keep, STDERR_FILENO) >= 0);
    expect(&t, 0, "one");
    if (!option || strcmp(option, "-E"))
        quit(&t);
    else
        finish(&t, 0, 7);
    close(keep);
    close(err);
    char said[512];
    read_file("said.txt", said, sizeof(said));
    return strstr(said, "cannot open a window") != NULL;
}

static void test_window_default(const char *viewer)
{
    still_desktop();
    CHECK(window_tried(viewer, NULL));
    CHECK(!window_tried(viewer, "-E")); /* its page belongs in the terminal */
}

static void test_opt_tui(const char *viewer)
{
    still_desktop();
    CHECK(!window_tried(viewer, "--tui"));
}

static void test_opt_gui(const char *viewer)
{
    still_desktop();
    CHECK(setenv("TERM_PROGRAM", "other", 1) == 0);
    CHECK(!window_tried(viewer, NULL));
    CHECK(window_tried(viewer, "--gui"));
    /* Without a terminal there is no text to fall back on. */
    char out[64], err[512];
    const char *args[] = {"--gui", "a.txt", NULL};
    CHECK(run_piped(viewer, args, NULL, out, sizeof(out), err, sizeof(err)) == 1);
    CHECK(out[0] == '\0' && strstr(err, "cannot open a window"));
}

static void test_interface_setting(const char *viewer)
{
    still_desktop();
    CHECK(mkdir("tamlinux", 0700) == 0);
    new_file("tamlinux/interface.ini", "tam-view = tui\n");
    CHECK(!window_tried(viewer, NULL));
    CHECK(window_tried(viewer, "--gui"));
}

/* Started from a menu: it asks which file to open. */
static void test_menu_start(const char *viewer)
{
    char home[256];
    CHECK(getcwd(home, sizeof(home)) && setenv("HOME", home, 1) == 0);
    new_file("a.txt", "one\ntwo\n");
    const char *const args[] = {"--tui", NULL};
    struct terminal t = start_argv(viewer, args, -1, -1, "xterm", 8, 60, NULL);
    bottom(&t, "Open file");
    press(&t, "absent\r");
    bottom(&t, "No such file");
    press(&t, "\017~/a.txt\r");
    expect(&t, 0, "one");
    quit(&t);

    /* Text sent to it is still the text to show. */
    char out[64], err[512];
    const char *piped[] = {"--tui", NULL};
    CHECK(run_piped(viewer, piped, "sent\n", out, sizeof(out), err, sizeof(err)) == 0);
    CHECK(!strcmp(out, "sent\n"));
}

static const struct {
    const char *name;
    void (*run)(const char *viewer);
} TESTS[] = {
    {"smoke", test_smoke},
    {"reload_keys", test_reload_keys},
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
    {"guidance", test_guidance},
    {"help_h", test_help_h},
    {"help_ctrl_g", test_help_ctrl_g},
    {"help_navigation", test_help_navigation},
    {"search_missing_back", test_search_missing_back},
    {"n_no_search", test_n_no_search},
    {"search_backspace", test_search_backspace},
    {"search_backspace_utf8", test_search_backspace_utf8},
    {"search_esc", test_search_esc},
    {"search_guidance", test_search_guidance},
    {"mark_file", test_mark_file},
    {"mark_case", test_mark_case},
    {"mark_bad", test_mark_bad},
    {"goto_bad", test_goto_bad},
    {"goto_unset", test_goto_unset},
    {"mark_esc", test_mark_esc},
    {"count_next", test_count_next},
    {"esc_count", test_esc_count},
    {"count_previous", test_count_previous},
    {"no_previous_file", test_no_previous_file},
    {"no_such_file", test_no_such_file},
    {"file_name_one", test_file_name_one},
    {"colon_q", test_colon_q},
    {"colon_esc", test_colon_esc},
    {"enter_line", test_enter_line},
    {"end", test_end},
    {"home", test_home},
    {"less_than", test_less_than},
    {"count_shown", test_count_shown},
    {"count_right", test_count_right},
    {"shift_right", test_shift_right},
    {"shift_left", test_shift_left},
    {"s_again", test_s_again},
    {"copy", test_copy},
    {"open_file", test_open_file},
    {"mouse_controls", test_mouse_controls},
    {"esc_search", test_esc_search},
    {"esc_follow", test_esc_follow},
    {"opt_quit_at_eof", test_opt_quit_at_eof},
    {"opt_no_quit_at_eof", test_opt_no_quit_at_eof},
    {"opt_color_always", test_opt_color_always},
    {"opt_color_auto", test_opt_color_auto},
    {"opt_no_color", test_opt_no_color},
    {"opt_color_never", test_opt_color_never},
    {"opt_hyperlinks_always", test_opt_hyperlinks_always},
    {"opt_hyperlinks_auto", test_opt_hyperlinks_auto},
    {"opt_no_hyperlinks", test_opt_no_hyperlinks},
    {"opt_hyperlinks_never", test_opt_hyperlinks_never},
    {"no_file_no_pipe", test_no_file_no_pipe},
    {"term_dumb", test_term_dumb},
    {"window_default", test_window_default},
    {"opt_tui", test_opt_tui},
    {"opt_gui", test_opt_gui},
    {"interface_setting", test_interface_setting},
    {"menu_start", test_menu_start},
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
    /* No test may open a window on the desktop it runs in. */
    CHECK(setenv("TAM_UI", "tui", 1) == 0 && unsetenv("WAYLAND_DISPLAY") == 0);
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
