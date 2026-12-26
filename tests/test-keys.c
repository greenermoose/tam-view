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

#include <ftw.h>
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

static const struct {
    const char *name;
    void (*run)(const char *viewer);
} TESTS[] = {
    {"smoke", test_smoke},
    {"link_tab", test_link_tab},
    {"colon_unknown", test_colon_unknown},
    {"option_unknown", test_option_unknown},
    // Add new tests above this line.
};

static int remove_one(const char *path, const struct stat *st, int type, struct FTW *ftw)
{
    (void)st, (void)type, (void)ftw;
    return remove(path);
}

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
    nftw(dir, remove_one, 8, FTW_DEPTH | FTW_PHYS);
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
