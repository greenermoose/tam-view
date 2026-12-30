#include "pty-harness.h"

static void test_watch(const char *viewer, const char *path)
{
    write_file(path, "one\ntwo\nthree\nfour\nfive");
    struct terminal t = start(viewer, path, -1, -1);
    expect(&t, 3, "/tmp/tam-view-test");
    append_file(path, "-extended\nsix\n");
    // A simultaneous rewrite in the visible region makes the append
    // observable without relying on a fixed sleep.
    int fd = open(path, O_WRONLY);
    CHECK(fd >= 0 && pwrite(fd, "ONE", 3, 0) == 3 && close(fd) == 0);
    expect(&t, 0, "ONE");
    fd = open(path, O_WRONLY);
    CHECK(fd >= 0 && pwrite(fd, "TWO", 3, 4) == 3 && close(fd) == 0);
    expect(&t, 1, "TWO");
    unsigned long long before = pty_bytes_read(t.child);
    append_file(path, "seven\n");
    settle(&t, before, 6);
    CHECK(contains(&t, 0, "ONE") && contains(&t, 2, "three"));
    send_key(&t, "\033[F");
    expect(&t, 2, "seven");
    append_file(path, "eight");
    expect(&t, 2, "eight");
    append_file(path, "-extended");
    expect(&t, 2, "eight-extended");

    // Atomic replacement and temporary absence both use the viewed path.
    char replacement[] = "/tmp/tam-view-watch-XXXXXX";
    fd = temp_file(replacement, 0);
    CHECK(fd >= 0 && close(fd) == 0);
    CHECK(rename(path, replacement) == 0);
    expect(&t, 3, "File unavailable");
    write_file(replacement, "after rotation\n");
    CHECK(rename(replacement, path) == 0);
    expect(&t, 0, "after rotation");
    write_file(path, "");
    expect(&t, 0, "   ");
    append_file(path, "new start\n");
    expect(&t, 0, "new start");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    write_file(path, "old first\nold second\nold third\n");
    fd = open(path, O_WRONLY | O_APPEND);
    CHECK(fd >= 0);
    char block[4096];
    memset(block, 'x', sizeof(block));
    for (size_t i = 63; i < sizeof(block); i += 64)
        block[i] = '\n';
    for (int i = 0; i < 20; i++)
        CHECK(write(fd, block, sizeof(block)) == (ssize_t)sizeof(block));
    CHECK(close(fd) == 0);
    append_file(path, "old fourth\nold fifth\n");
    t = start_args(viewer, "--no-watch", path, -1, -1);
    expect(&t, 0, "old first");
    write_file(path, "new first\nnew second\nnew third\nnew fourth\nnew fifth\n");
    send_key(&t, "\033[F");
    expect(&t, 2, "old fifth");
    send_key(&t, "F");
    expect(&t, 3, "Watch disabled");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    write_file(path, "# Title\n\nFirst paragraph.\n\nSecond paragraph.\n\n"
                     "Third paragraph.\n\nFourth paragraph.\n\nFifth paragraph.\n");
    t = start_args(viewer, "-R", path, -1, -1);
    expect(&t, 0, "Title");
    send_key(&t, "\005Go to Line\r6\r");
    expect(&t, 0, "Second paragraph.");
    char saved[] = "/tmp/tam-view-watch-save-XXXXXX";
    fd = temp_file(saved, 0);
    CHECK(fd >= 0 && close(fd) == 0);
    write_file(saved, "# Title\n\nInserted above.\n\nFirst paragraph.\n\n"
                      "Second paragraph.\n\nNEW third paragraph.\n\nFourth paragraph.\n");
    CHECK(rename(saved, path) == 0);
    expect(&t, 2, "NEW third paragraph.");
    CHECK(contains(&t, 0, "Second paragraph."));
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);
}

static void test_pipe_follow(const char *viewer)
{
    int stream[2];
    CHECK(pipe(stream) == 0);
    struct terminal t = start(viewer, "-", stream[0], stream[1]);
    close(stream[0]);
    started(&t, viewer);
    expect_blank(&t, 3);
    const char initial[] = "log1\nlog2\nlog3\nlog4\n";
    CHECK(write(stream[1], initial, sizeof(initial) - 1) == (ssize_t)sizeof(initial) - 1);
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

static void test_page_overlap(const char *viewer, const char *path)
{
    write_file(path, "row 1\nrow 2\nrow 3\nrow 4\nrow 5\nrow 6\nrow 7\n");
    struct terminal t = start_sized(viewer, "--overlap=1", path, -1, -1,
                                    "linux", 5, 44, NULL);
    expect(&t, 3, "row 4");
    send_key(&t, "\033[6~");
    expect(&t, 0, "row 4");
    expect(&t, 3, "row 7");
    send_key(&t, "b");
    expect(&t, 0, "row 1");
    size(&t, 6, 44);
    expect(&t, 4, "row 5");
    send_key(&t, "\033[6~");
    expect(&t, 0, "row 5");
    expect(&t, 5, "End of file");
    expect_blank(&t, 3);
    expect_blank(&t, 4);
    send_key(&t, "\033[5~");
    expect(&t, 0, "row 1");
    send_key(&t, "q");
    finish(&t, 0, 5);
    close_terminal(&t);

    write_file(path, "row 1\nrow 2\nrow 3\nrow 4\nrow 5\n");
    t = start_args(viewer, "--overlap=0", path, -1, -1);
    expect(&t, 2, "row 3");
    send_key(&t, " ");
    expect(&t, 3, "End of file");
    CHECK(contains(&t, 0, "row 4") && contains(&t, 1, "row 5"));
    expect_blank(&t, 2);
    send_key(&t, " b");
    expect(&t, 0, "row 1");
    send_key(&t, "  q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "row 4") && contains(&t, 1, "row 5"));
    expect_blank(&t, 2);
    close_terminal(&t);

    write_file(path, "AAAAAAAAAABBBBBBBBBBCCCCCCCCCCDDDDDDDDDD\nrow 5\n");
    t = start_sized(viewer, "--overlap=99", path, -1, -1,
                    "linux", 4, 10, NULL);
    expect(&t, 2, "CCCCCCCCCC");
    send_key(&t, " ");
    expect(&t, 0, "BBBBBBBBBB");
    expect(&t, 2, "DDDDDDDDDD");
    send_key(&t, "b");
    expect(&t, 0, "AAAAAAAAAA");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);
}

static void test_short_screen(const char *viewer, const char *path)
{
    write_file(path, "only row\n");
    const char *prior = "old first\r\nold second\r\nold prompt";
    struct terminal t = start_sized(viewer, path, NULL, -1, -1,
                                    "linux", 9, 44, prior);
    expect(&t, 8, "End of file");
    CHECK(contains(&t, 0, "only row"));
    for (int row = 1; row < 8; row++)
        expect_blank(&t, row);
    send_key(&t, "q");
    finish(&t, 0, 8);
    CHECK(contains(&t, 0, "only row"));
    close_terminal(&t);

    t = start_sized(viewer, "-E", path, -1, -1, "linux", 9, 44, prior);
    finish(&t, 0, 8);
    CHECK(contains(&t, 0, "only row"));
    for (int row = 1; row < 8; row++)
        expect_blank(&t, row);
    close_terminal(&t);

    t = start_sized(viewer, path, NULL, -1, -1, "linux", 1, 44, NULL);
    expect(&t, 0, "only row");
    send_key(&t, "q");
    finish(&t, 0, 0);
    close_terminal(&t);
}

static void test_empty_compact(const char *viewer)
{
    const char *prior = "stderr line 1\r\nstderr line 2\r\n";

    // Open empty pipe: wait silently without blanking prior output; q exits cleanly.
    int stream[2];
    CHECK(pipe(stream) == 0);
    struct terminal t = start_sized(viewer, "-", NULL, stream[0], stream[1],
                                    "linux", 6, 44, prior);
    close(stream[0]);
    expect(&t, 0, "stderr line 1");
    expect(&t, 1, "stderr line 2");
    started(&t, viewer);
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2"));
    expect_blank(&t, 2);
    send_key(&t, "q");
    finish(&t, 0, 2);
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2"));
    close(stream[1]);
    close_terminal(&t);

    // Concurrent bare-LF stderr while tam-view is running must not staircase (OPOST kept on).
    CHECK(pipe(stream) == 0);
    t = start_sized(viewer, "-", NULL, stream[0], stream[1],
                    "linux", 6, 44, NULL);
    close(stream[0]);
    for (int i = 0; i < 60; i++) {
        struct termios now;
        CHECK(tcgetattr(t.slave, &now) == 0);
        if (!(now.c_lflag & ICANON)) {
            CHECK((now.c_oflag & OPOST) == (t.initial.c_oflag & OPOST));
            break;
        }
        drain(&t, 20);
    }
    const char err_text[] = "stderr line 1\nstderr line 2\n";
    CHECK(write(t.slave, err_text, sizeof(err_text) - 1) == (ssize_t)sizeof(err_text) - 1);
    CHECK(close(stream[1]) == 0);
    expect(&t, 2, "End of file (q quit)");
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2"));
    send_key(&t, "q");
    finish(&t, 0, 2);
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2") &&
          contains(&t, 2, "shell>"));
    close_terminal(&t);

    // Empty pipe reaching EOF: show single status line on current row, no blanking.
    CHECK(pipe(stream) == 0);
    t = start_sized(viewer, "-", NULL, stream[0], stream[1],
                    "linux", 6, 44, prior);
    close(stream[0]);
    CHECK(close(stream[1]) == 0);
    expect(&t, 2, "End of file (q quit)");
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2"));
    expect_blank(&t, 3);
    send_key(&t, "q");
    finish(&t, 0, 2);
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2") &&
          contains(&t, 2, "shell>"));
    close_terminal(&t);

    // Empty pipe with -E (--quit-at-eof): exit immediately without blanking.
    CHECK(pipe(stream) == 0);
    t = start_sized(viewer, "-E", "-", stream[0], stream[1],
                    "linux", 6, 44, prior);
    close(stream[0]);
    CHECK(close(stream[1]) == 0);
    finish(&t, 0, 2);
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2") &&
          contains(&t, 2, "shell>"));
    close_terminal(&t);

    // Named 0-byte file: compact status on current row, and clean transition when appended.
    char empty_path[] = "/tmp/tam-view-empty-XXXXXX";
    int fd = temp_file(empty_path, 0);
    CHECK(fd >= 0);
    close(fd);

    t = start_sized(viewer, empty_path, NULL, -1, -1,
                    "linux", 6, 44, prior);
    expect(&t, 2, "End of file (q quit)");
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2"));
    send_key(&t, "q");
    finish(&t, 0, 2);
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2") &&
          contains(&t, 2, "shell>"));
    close_terminal(&t);

    t = start_sized(viewer, empty_path, NULL, -1, -1,
                    "linux", 6, 44, prior);
    expect(&t, 2, "End of file (q quit)");
    CHECK(contains(&t, 0, "stderr line 1") && contains(&t, 1, "stderr line 2"));
    write_file(empty_path, "arrived line\n");
    expect(&t, 0, "arrived line");
    expect(&t, 5, "End of file (q quit)");
    send_key(&t, "q");
    finish(&t, 0, 5);
    CHECK(contains(&t, 0, "arrived line"));
    close_terminal(&t);

    CHECK(unlink(empty_path) == 0);
}

static void test_pipe_page(const char *viewer)
{
    int input[2];
    CHECK(pipe(input) == 0);
    struct terminal t = start_args(viewer, "--overlap=0", "-", input[0], input[1]);
    close(input[0]);
    CHECK(write(input[1], "a\nb\nc\n", 6) == 6);
    expect(&t, 2, "c");
    send_key(&t, " ");
    expect(&t, 3, "Waiting for input");
    CHECK(contains(&t, 0, "a"));
    CHECK(write(input[1], "d\n", 2) == 2);
    expect(&t, 0, "d");
    send_key(&t, " ");
    CHECK(close(input[1]) == 0);
    expect(&t, 3, "End of file");
    CHECK(contains(&t, 0, "d"));
    expect_blank(&t, 1);
    expect_blank(&t, 2);
    send_key(&t, "b");
    expect(&t, 0, "a");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);
}

static void test_attention_in_place(const char *viewer)
{
    // B4: moving the attention line repaints the page in place. A full
    // page printed below the old one scrolls the screen once per row,
    // which the reader sees as the whole window jumping.
    char md[] = "/tmp/tam-view-attn-XXXXXX.md";
    int fd = temp_file(md, 3);
    CHECK(fd >= 0 && close(fd) == 0);
    write_file(md, "# Head\n\nLine one\n\nLine two\n\nLine three\n\n"
                   "Line four\n\nLine five\n\nLine six\n\nLine seven\n\n"
                   "Line eight\n\nLine nine\n\n[Link](#head)\n");
    struct terminal t = start_sized(viewer, "--ascii", md, -1, -1,
                                    "xterm-256color", 6, 40, NULL);
    expect(&t, 0, "Head");
    footer(&t, "L1 ");
    CHECK(strstr(t.screen.cell[5], "L1 ") != NULL);

    int before = t.screen.scrolls;
    send_key(&t, "\033[B");
    footer(&t, "L2 ");
    send_key(&t, "\033[A");
    footer(&t, "L1 ");
    send_key(&t, "jjjjjjjjj");
    footer(&t, "L10 ");
    CHECK(strstr(t.screen.cell[5], "L10 ") != NULL);
    send_key(&t, "kkk");
    footer(&t, "L7 ");
    CHECK(strstr(t.screen.cell[5], "L7 ") != NULL);
    CHECK(t.screen.scrolls == before);
    // Each frame arrives whole inside synchronized output. The end marker is
    // written after the text, so it may not have been read yet.
    for (int i = 0; i < 60 && t.screen.sync_begin != t.screen.sync_end; i++)
        drain(&t, 50);
    CHECK(t.screen.sync_begin > 0 && t.screen.sync_begin == t.screen.sync_end);

    send_key(&t, "q");
    finish(&t, 0, 5);
    close_terminal(&t);
    CHECK(unlink(md) == 0);
}

static void test_docs(const char *viewer)
{
    char dir[] = "/tmp/tam-view-docs-XXXXXX";
    CHECK(temp_folder(dir) != NULL);

    const char *lua = getenv("LUA");
    if (!lua || !*lua)
        lua = "lua";
    pid_t gen = fork();
    CHECK(gen >= 0);
    if (gen == 0) {
        execlp(lua, lua, "tests/doc-fixtures.lua", dir, (char *)NULL);
        _exit(127);
    }
    int st = 0;
    CHECK(waitpid(gen, &st, 0) == gen && WIFEXITED(st) && WEXITSTATUS(st) == 0);

    char pdf[128], scan[128], bad_pdf[128], docx[128], empty_docx[128], bad_docx[128];
    snprintf(pdf, sizeof(pdf), "%s/sample.pdf", dir);
    snprintf(scan, sizeof(scan), "%s/image-only.pdf", dir);
    snprintf(bad_pdf, sizeof(bad_pdf), "%s/damaged.pdf", dir);
    snprintf(docx, sizeof(docx), "%s/sample.docx", dir);
    snprintf(empty_docx, sizeof(empty_docx), "%s/empty.docx", dir);
    snprintf(bad_docx, sizeof(bad_docx), "%s/damaged.docx", dir);

    // Interactive console (TERM=linux) viewing with tam-glot available.
    struct terminal t = start(viewer, pdf, -1, -1);
    expect(&t, 0, "Hello from PDF");
    CHECK(!contains(&t, 0, "%PDF-"));
    // Pressing R still allows toggling raw view explicitly.
    send_key(&t, "R");
    expect(&t, 0, "%PDF-1.7");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    t = start(viewer, docx, -1, -1);
    expect(&t, 0, "Word Heading");
    expect(&t, 1, "============");
    send_key(&t, "\033[F");
    expect(&t, 2, "Hello from Word document.");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    // Image-only PDF and empty Word show a clear no-text notice.
    t = start(viewer, scan, -1, -1);
    expect(&t, 0, "No extractable text in this PDF document");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    t = start(viewer, empty_docx, -1, -1);
    expect(&t, 0, "No extractable text in this Word document");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    // Damaged PDF and Word show a clear error notice instead of raw binary bytes.
    t = start(viewer, bad_pdf, -1, -1);
    expect(&t, 0, "Cannot read PDF document:");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    t = start(viewer, bad_docx, -1, -1);
    expect(&t, 0, "Cannot read Word document:");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    // Missing tam-glot on PATH shows a clear notice in interactive mode.
    const char *old_path = getenv("PATH");
    char *saved_path = old_path ? strdup(old_path) : NULL;
    CHECK(setenv("PATH", dir, 1) == 0);
    t = start(viewer, pdf, -1, -1);
    expect(&t, 0, "Cannot read PDF document: tam-glot is not");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);
    if (saved_path) {
        CHECK(setenv("PATH", saved_path, 1) == 0);
        free(saved_path);
    } else {
        unsetenv("PATH");
    }

    remove_tree(dir);
}

int main(int argc, char **argv)
{
    CHECK(argc == 2);
    CHECK(unsetenv("NO_COLOR") == 0);
    CHECK(setenv("TAM_UI", "tui", 1) == 0 && unsetenv("WAYLAND_DISPLAY") == 0);
    char path[] = "/tmp/tam-view-test-XXXXXX";
    int fd = temp_file(path, 0);
    CHECK(fd >= 0 && close(fd) == 0);

    test_watch(argv[1], path);
    test_pipe_follow(argv[1]);
    test_page_overlap(argv[1], path);
    test_short_screen(argv[1], path);
    test_pipe_page(argv[1]);
    test_attention_in_place(argv[1]);

    write_file(path, "01 one\n02 two\n03 three\n04 four\n05 five\n"
                     "06 six\n07 needle.[x]\n08 eight\n09 nine\n"
                     "10 needle.[x]\n11 eleven\n12 twelve\n13 thirteen\n14 end");
    struct terminal t = start(argv[1], path, -1, -1);
    expect(&t, 0, "01 one");
    expect(&t, 3, "/tmp/tam-view-test");
    send_key(&t, "\033[B");
    expect(&t, 0, "02 two");
    expect(&t, 2, "04 four");
    send_key(&t, "k");
    expect(&t, 0, "01 one");
    send_key(&t, " ");
    expect(&t, 0, "02 two");
    expect(&t, 2, "04 four");
    send_key(&t, "\033[5~");
    expect(&t, 0, "01 one");
    send_key(&t, "d");
    expect(&t, 0, "03 three");
    send_key(&t, "u");
    expect(&t, 0, "01 one");
    send_key(&t, "/needle\\.\\[x\\]\r");
    expect(&t, 0, "07 needle.[x]");
    send_key(&t, "n");
    expect(&t, 0, "10 needle.[x]");
    send_key(&t, "N");
    expect(&t, 0, "07 needle.[x]");
    send_key(&t, "ma");
    send_key(&t, "\005Go to Line\r11\r");
    expect(&t, 0, "11 eleven");
    send_key(&t, "'a");
    expect(&t, 0, "07 needle.[x]");
    send_key(&t, "''");
    expect(&t, 0, "11 eleven");
    send_key(&t, "?^10 needle\\.\r");
    expect(&t, 0, "10 needle.[x]");
    send_key(&t, "/[unclosed\r");
    expect(&t, 3, "Invalid pattern");
    send_key(&t, "/missing\r");
    expect(&t, 3, "Pattern not found");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "10 needle.[x]") && contains(&t, 2, "12 twelve"));
    close_terminal(&t);

    write_file(path, "first\nsecond\nthird");
    t = start(argv[1], path, -1, -1);
    expect(&t, 3, "End of file (q quit)");
    CHECK(contains(&t, 0, "first") && contains(&t, 2, "third"));
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "first") && contains(&t, 2, "third"));
    close_terminal(&t);

    // -E / --quit-at-eof automatically returns to the shell at EOF.
    t = start_args(argv[1], "-E", path, -1, -1);
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "first") && contains(&t, 2, "third"));
    close_terminal(&t);

    write_file(path, "");
    t = start(argv[1], path, -1, -1);
    expect(&t, 0, "End of file (q quit)");
    send_key(&t, "q");
    finish(&t, 0, 0);
    close_terminal(&t);

    write_file(path, "first\nsecond\nthird\nfourth\nfifth\n");
    t = start(argv[1], path, -1, -1);
    expect(&t, 3, "/tmp/tam-view-test");
    send_key(&t, " ");
    expect(&t, 0, "second");
    send_key(&t, " ");
    expect(&t, 3, "End of file (q quit)");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "third") && contains(&t, 2, "fifth"));
    close_terminal(&t);

    fd = open(path, O_WRONLY);
    CHECK(fd >= 0);
    CHECK(lseek(fd, (off_t)8 * 1024 * 1024 * 1024, SEEK_SET) >= 0);
    const char tail[] = "\nlast-2\nlast-1\nlast";
    CHECK(write(fd, tail, sizeof(tail) - 1) == (ssize_t)sizeof(tail) - 1);
    CHECK(close(fd) == 0);
    t = start(argv[1], path, -1, -1);
    expect(&t, 3, "/tmp/tam-view-test");
    send_key(&t, "\033[F");
    expect(&t, 3, "End of file (q quit)");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "last-2") && contains(&t, 2, "last"));
    close_terminal(&t);

    int stream[2];
    CHECK(pipe(stream) == 0);
    t = start(argv[1], NULL, stream[0], stream[1]);
    close(stream[0]);
    started(&t, argv[1]);
    expect_blank(&t, 3);
    const char chunk[] = "alpha\nbeta\ngamma\ndelta\n";
    CHECK(write(stream[1], chunk, sizeof(chunk) - 1) == (ssize_t)sizeof(chunk) - 1);
    expect(&t, 2, "gamma");
    send_key(&t, "j");
    expect(&t, 2, "delta");
    send_key(&t, "k");
    expect(&t, 0, "alpha");
    send_key(&t, "/later\r");
    expect(&t, 3, "Searching");
    send_key(&t, "\033");
    expect(&t, 3, "Canceled");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "alpha") && contains(&t, 2, "gamma"));
    close(stream[1]);
    close_terminal(&t);

    CHECK(pipe(stream) == 0);
    t = start(argv[1], "-", stream[0], stream[1]);
    close(stream[0]);
    CHECK(write(stream[1], "a\n", 2) == 2);
    expect(&t, 0, "a");
    send_key(&t, "j");
    expect(&t, 3, "Waiting for input");
    CHECK(contains(&t, 0, "a"));
    CHECK(write(stream[1], "b", 1) == 1);
    CHECK(close(stream[1]) == 0);
    expect(&t, 3, "End of file (q quit)");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 1, "b"));
    close_terminal(&t);

    write_file(path, "one\ntwo\nthree\nfour\nfive\nsix\nseven\neight\n");
    t = start(argv[1], path, -1, -1);
    expect(&t, 3, "/tmp/tam-view-test");
    /* Ctrl+Z is Undo (nothing to undo here): the viewer keeps running. */
    unsigned long long before = pty_bytes_read(t.child);
    send_key(&t, "\032");
    settle(&t, before, 1);
    CHECK(waitpid(t.child, NULL, WNOHANG | WUNTRACED) == 0);
    /* Ctrl+P pauses. */
    send_key(&t, "\020");
    CHECK(WIFSTOPPED(wait_child(&t, WUNTRACED)));
    restored(&t);
    CHECK(kill(t.child, SIGCONT) == 0);
    size(&t, 5, 40);
    expect(&t, 4, "/tmp/tam-view-test");
    CHECK(strstr(t.screen.cell[4], "1-4/8") != NULL);
    CHECK(strstr(t.screen.cell[4], "v" VIEW_VERSION) != NULL);
    CHECK(contains(&t, 0, "one") && contains(&t, 3, "four"));
    CHECK(kill(t.child, SIGTERM) == 0);
    finish(&t, 128 + SIGTERM, 4);
    CHECK(contains(&t, 0, "one") && contains(&t, 3, "four"));
    close_terminal(&t);

    // Horizontal scrolling & chop toggle.
    write_file(path, "01234567890123456789012345678901234567890123456789\n"
                     "......................line2\n"
                     "......................line3\n"
                     "......................line4\n"
                     "......................line5\n");
    t = start(argv[1], path, -1, -1);
    expect(&t, 0, "01234567890123456789012345678901234567890123");
    send_key(&t, "\033[C");
    expect(&t, 0, "2345678901234567890123456789");
    expect(&t, 1, "line2");
    send_key(&t, "\033[D");
    expect(&t, 0, "01234567890123456789012345678901234567890123");
    send_key(&t, "S");
    expect(&t, 1, "......................line2");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    // Multiple-file navigation.
    char path2[] = "/tmp/tam-view-test2-XXXXXX";
    int fd2 = temp_file(path2, 0);
    CHECK(fd2 >= 0 && close(fd2) == 0);
    write_file(path, "file1-a\nfile1-b\nfile1-c\nfile1-d\n");
    write_file(path2, "file2-a\nfile2-b\nfile2-c\nfile2-d\n");
    t = start_args(argv[1], path, path2, -1, -1);
    expect(&t, 0, "file1-a");
    expect(&t, 3, "(file 1 of 2)");
    send_key(&t, " ");
    expect(&t, 3, "End of file");
    send_key(&t, ":n");
    expect(&t, 0, "file2-a");
    expect(&t, 3, "(file 2 of 2)");
    send_key(&t, ":p");
    expect(&t, 3, "End of file");
    send_key(&t, "\033[H");
    expect(&t, 0, "file1-a");
    send_key(&t, "2:x");
    expect(&t, 0, "file2-a");
    send_key(&t, ":f");
    expect(&t, 3, "file 2 of 2:");
    send_key(&t, " ");
    expect(&t, 3, "End of file (q quit)");
    send_key(&t, "18446744073709551615:n");
    expect(&t, 3, "No next file");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 0, "file2-b") && contains(&t, 2, "file2-d"));
    close_terminal(&t);
    CHECK(unlink(path2) == 0);

    // Follow mode on a growing file.
    write_file(path, "log-1\nlog-2\nlog-3\nlog-4\n");
    t = start(argv[1], path, -1, -1);
    expect(&t, 0, "log-1");
    send_key(&t, "F");
    expect(&t, 2, "log-4");
    expect(&t, 3, "Waiting for data");
    fd = open(path, O_WRONLY | O_APPEND);
    CHECK(fd >= 0);
    CHECK(write(fd, "log-5\n", 6) == 6);
    CHECK(close(fd) == 0);
    expect(&t, 2, "log-5");
    send_key(&t, "\033");
    expect(&t, 3, "Follow stopped");
    send_key(&t, "q");
    finish(&t, 0, 3);
    CHECK(contains(&t, 2, "log-5"));
    close_terminal(&t);

    // Render mode (-R), styling, C toggle, search highlight + Esc clear, and --no-color.
    write_file(path, "# Heading\n\n- bullet\n\nline3\nline4\n");
    t = start_args(argv[1], "-R", path, -1, -1);
    expect(&t, 0, "Heading");
    expect(&t, 1, "=======");
    CHECK(t.screen.styled[0][0]);
    CHECK(t.screen.sgr_count > 0);
    send_key(&t, "C");
    expect(&t, 3, "Color off");
    CHECK(!t.screen.styled[0][0]);
    send_key(&t, "C");
    expect(&t, 3, "Color on");
    CHECK(t.screen.styled[0][0]);
    send_key(&t, "R");
    expect(&t, 0, "# Heading");
    expect(&t, 3, "Raw mode");
    send_key(&t, "/Heading\r");
    expect_styled(&t, 0, 2, true);
    send_key(&t, "\033");
    expect(&t, 3, "Highlight cleared");
    CHECK(!t.screen.styled[0][2]);
    send_key(&t, "R");
    expect(&t, 0, "Heading");
    expect(&t, 3, "Render mode");
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    // --no-color suppresses all SGR output in interactive mode.
    t = start_args(argv[1], "--no-color", path, -1, -1);
    expect(&t, 0, "# Heading");
    send_key(&t, "/Heading\r");
    expect(&t, 0, "# Heading");
    CHECK(t.screen.sgr_count == 0);
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);

    // NO_COLOR=1 suppresses all SGR output by default.
    CHECK(setenv("NO_COLOR", "1", 1) == 0);
    t = start_args(argv[1], "-R", path, -1, -1);
    expect(&t, 0, "Heading");
    CHECK(t.screen.sgr_count == 0);
    CHECK(t.screen.osc8_open_count == 0);
    send_key(&t, "q");
    finish(&t, 0, 3);
    close_terminal(&t);
    CHECK(unsetenv("NO_COLOR") == 0);

    // 0.4.0: Attention line on Markdown/HTML, footer L<n> <top>-<bot>/<total> v0.4.0,
    // Right/Left link following & history, mock xdg-open, and OSC 8 on xterm-256color.
    {
        char dir[] = "/tmp/tam-view-links-XXXXXX";
        CHECK(temp_folder(dir) != NULL);
        char md_path[256], html_path[256], mock_bin[256], mock_log[256];
        snprintf(md_path, sizeof(md_path), "%s/index.md", dir);
        snprintf(html_path, sizeof(html_path), "%s/other.html", dir);
        snprintf(mock_bin, sizeof(mock_bin), "%s/xdg-open", dir);
        snprintf(mock_log, sizeof(mock_log), "%s/opened.txt", dir);

        int mfd = open(md_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        CHECK(mfd >= 0);
        const char *md_doc =
            "# Top\n\n"
            "Go [A](other.html#s%25202) [B](http://x.org) [C](no.md)\n\n"
            "Jump [Target](#target)\n\n"
            "## Target\n\n"
            "Reached target.\n";
        CHECK(write(mfd, md_doc, strlen(md_doc)) == (ssize_t)strlen(md_doc));
        CHECK(close(mfd) == 0);

        int hfd = open(html_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        CHECK(hfd >= 0);
        const char *html_doc =
            "<html><body><h1>Other Page</h1><p>First</p>"
            "<h2 id=\"s%202\">Section Two <a href=\"no.html\">Bad</a></h2><p>Body</p></body></html>";
        CHECK(write(hfd, html_doc, strlen(html_doc)) == (ssize_t)strlen(html_doc));
        CHECK(close(hfd) == 0);

        int bfd = open(mock_bin, O_WRONLY | O_CREAT | O_TRUNC, 0755);
        CHECK(bfd >= 0);
        char script[512];
        snprintf(script, sizeof(script), "#!/bin/sh\nprintf '%%s\\n' \"$1\" > '%s'\n", mock_log);
        CHECK(write(bfd, script, strlen(script)) == (ssize_t)strlen(script));
        CHECK(close(bfd) == 0);

        const char *old_path = getenv("PATH");
        char new_path[4096];
        snprintf(new_path, sizeof(new_path), "%s:%s", dir, old_path ? old_path : "/usr/bin");
        CHECK(setenv("PATH", new_path, 1) == 0);

        t = start_env(argv[1], "--ascii", md_path, -1, -1, "xterm-256color");
        size(&t, 6, 54);
        expect(&t, 0, "Top");
        // Footer shows L1 and version v0.4.0.
        for (int i = 0; i < 60; i++) {
            if (strstr(t.screen.cell[5], "L1 ") && strstr(t.screen.cell[5], "v" VIEW_VERSION))
                break;
            drain(&t, 50);
        }
        CHECK(strstr(t.screen.cell[5], "L1 ") != NULL);
        CHECK(strstr(t.screen.cell[5], "v" VIEW_VERSION) != NULL);
        CHECK(t.screen.osc8_open_count > 0);
        CHECK(t.screen.osc8_open_count == t.screen.osc8_close_count);

        // Move attention line down to row 3 ("Go Local (other.html#sec%25202) or Ext (...)").
        send_key(&t, "\033[B\033[B\033[B");
        for (int i = 0; i < 60; i++) {
            if (strstr(t.screen.cell[5], "L4 "))
                break;
            drain(&t, 50);
        }
        CHECK(strstr(t.screen.cell[5], "L4 ") != NULL);

        // Right arrow follows first link on row ("other.html#s%25202") and lands on Section Two (L6).
        send_key(&t, "\033[C");
        expect(&t, 1, "Section Two");
        footer(&t, "L6 ");
        CHECK(strstr(t.screen.cell[5], "L6 ") != NULL);

        // Following a broken link ("no.html") from other.html fails and rolls back its history push,
        // so Left still returns to index.md (Finding 7).
        send_key(&t, "\033[C");
        expect(&t, 5, "/tmp/tam-view-links-");
        send_key(&t, "\033[D");
        expect(&t, 0, "Top");

        // Down steps to second link on row ("http://x.org").
        // Resize preserves focus on the second link on the row (Finding 8).
        footer(&t, "L4 ");
        unsigned long long sent = pty_bytes_read(t.child);
        send_key(&t, "\033[B");
        settle(&t, sent, 3);
        size(&t, 6, 60);
        int vcol = 59 - (int)(1 + strlen(VIEW_VERSION));
        for (int i = 0; i < 3000 && t.screen.cell[5][vcol] != 'v'; i++)
            drain(&t, 1);
        CHECK(t.screen.cell[5][vcol] == 'v');

        // First press arms external link; any other key cancels it; two presses invoke xdg-open (B3).
        send_key(&t, "\033[C");
        expect(&t, 5, "Press again to open: http://x.org");
        send_key(&t, "\033");
        footer(&t, "L4 ");
        send_key(&t, "\033[C");
        expect(&t, 5, "Press again to open: http://x.org");
        send_key(&t, "\033[C");
        expect(&t, 5, "Started opener: http://x.org");

        // Verify mock xdg-open received exact URL.
        bool logged = false;
        for (int i = 0; i < 40; i++) {
            FILE *lf = fopen(mock_log, "r");
            if (lf) {
                char line[128] = {0};
                if (fgets(line, sizeof(line), lf) &&
                    strncmp(line, "http://x.org", 12) == 0) {
                    logged = true;
                }
                fclose(lf);
                if (logged)
                    break;
            }
            drain(&t, 25);
        }
        CHECK(logged);

        // Step to third link on row ("no.md"); failed open reports error (Finding 7).
        send_key(&t, "\033[B");
        send_key(&t, "\033[C");
        expect(&t, 5, "/tmp/tam-view-links-");

        send_key(&t, "q");
        finish(&t, 0, 5);
        close_terminal(&t);

        if (old_path)
            setenv("PATH", old_path, 1);
        unlink(mock_log);
        unlink(mock_bin);
        unlink(html_path);
        unlink(md_path);
        rmdir(dir);
    }

    {
        int input[2];
        CHECK(pipe(input) == 0);
        t = start_args(argv[1], "-R", NULL, input[0], input[1]);
        close(input[0]);
        CHECK(write(input[1], "# First\n", 8) == 8);
        expect(&t, 0, "First");
        expect(&t, 1, "=====");
        CHECK(!contains(&t, 0, "# First"));
        send_key(&t, "q");
        finish(&t, 0, 3);
        close(input[1]);
        close_terminal(&t);

        // B2: >64 KiB Markdown document piped in two halves separated by a pause.
        CHECK(pipe(input) == 0);
        t = start_args(argv[1], "-R", NULL, input[0], input[1]);
        close(input[0]);
        for (int p = 1; p <= 100; p++) {
            char para[512];
            int n = snprintf(para, sizeof(para),
                "Paragraph %d: lorem ipsum dolor sit amet, consectetur adipiscing elit. "
                "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. "
                "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris "
                "nisi ut aliquip ex ea commodo consequat duis aute irure dolor in "
                "reprehenderit in voluptate velit esse cillum dolore eu fugiat.\n\n",
                p);
            CHECK(write(input[1], para, (size_t)n) == n);
        }
        expect(&t, 0, "Paragraph 1:");
        for (int p = 101; p <= 199; p++) {
            char para[512];
            int n = snprintf(para, sizeof(para),
                "Paragraph %d: lorem ipsum dolor sit amet, consectetur adipiscing elit. "
                "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. "
                "Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris "
                "nisi ut aliquip ex ea commodo consequat duis aute irure dolor in "
                "reprehenderit in voluptate velit esse cillum dolore eu fugiat.\n\n",
                p);
            CHECK(write(input[1], para, (size_t)n) == n);
        }
        const char *last_para = "Paragraph 200 final line.\n";
        CHECK(write(input[1], last_para, strlen(last_para)) == (ssize_t)strlen(last_para));
        close(input[1]);
        send_key(&t, "\033[F");
        expect(&t, 2, "Paragraph 200 final line.");
        send_key(&t, "q");
        finish(&t, 0, 3);
        close_terminal(&t);

        // Auto-detect piped HTML in interactive mode without -R.
        CHECK(pipe(input) == 0);
        t = start_args(argv[1], "--ascii", NULL, input[0], input[1]);
        close(input[0]);
        const char *piped_html = "<!DOCTYPE html><html><body><h1>Piped HTML</h1></body></html>\n";
        CHECK(write(input[1], piped_html, strlen(piped_html)) == (ssize_t)strlen(piped_html));
        close(input[1]);
        expect(&t, 0, "Piped HTML");
        expect(&t, 1, "==========");
        send_key(&t, "q");
        finish(&t, 0, 3);
        close_terminal(&t);
    }
    test_empty_compact(argv[1]);
    test_docs(argv[1]);
    CHECK(unlink(path) == 0);
    puts("PTY: ok");
    return 0;
}
