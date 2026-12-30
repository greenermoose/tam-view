#include "view.h"

#include <tam.h>

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#define VIEW_DOC_MAX_INPUT  (64u * 1024u * 1024u)
#define VIEW_DOC_TIMEOUT_MS 30000

static bool has_ext(const char *path, const char *ext)
{
    if (!path || !ext)
        return false;
    size_t plen = strlen(path);
    size_t elen = strlen(ext);
    if (plen <= elen)
        return false;
    return strcasecmp(path + plen - elen, ext) == 0;
}

static bool bytes_contain(const unsigned char *haystack, size_t hlen,
                          const char *needle, size_t nlen)
{
    if (nlen == 0 || hlen < nlen)
        return false;
    for (size_t i = 0; i + nlen <= hlen; i++) {
        if (memcmp(haystack + i, needle, nlen) == 0)
            return true;
    }
    return false;
}

static bool source_contains_word_dir(struct tam_source *s)
{
    static const char marker[] = "word/";
    const size_t mlen = sizeof(marker) - 1;
    const off_t limit = 65536;
    size_t matched = 0;

    for (off_t off = 0; off < limit; off++) {
        int b = tam_source_byte(s, off);
        if (b < 0)
            break;
        if ((unsigned char)b == (unsigned char)marker[matched]) {
            matched++;
            if (matched == mlen)
                return true;
        } else {
            matched = ((unsigned char)b == (unsigned char)marker[0]) ? 1 : 0;
        }
    }
    return false;
}

enum view_doc_kind view_doc_detect(const char *path, struct tam_source *s)
{
    static const unsigned char cfb[] = {
        0xd0, 0xcf, 0x11, 0xe0, 0xa1, 0xb1, 0x1a, 0xe1
    };
    unsigned char head[1024];
    size_t n = 0;

    if (s) {
        while (n < sizeof(head)) {
            int b = tam_source_byte(s, (off_t)n);
            if (b < 0)
                break;
            head[n++] = (unsigned char)b;
        }
    }

    if (bytes_contain(head, n, "%PDF-", 5))
        return VIEW_DOC_PDF;

    if (n >= 4 && memcmp(head, "PK\x03\x04", 4) == 0) {
        if (has_ext(path, ".docx"))
            return VIEW_DOC_DOCX;
        if (s && source_contains_word_dir(s))
            return VIEW_DOC_DOCX;
    }

    if (n >= sizeof(cfb) && memcmp(head, cfb, sizeof(cfb)) == 0 &&
        has_ext(path, ".doc"))
        return VIEW_DOC_LEGACY_DOC;

    if (has_ext(path, ".pdf"))
        return VIEW_DOC_PDF;
    if (has_ext(path, ".docx"))
        return VIEW_DOC_DOCX;

    return VIEW_DOC_NONE;
}

static bool is_blank_text(const char *s, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n' &&
            c != '\f' && c != '\v')
            return false;
    }
    return true;
}

static void extract_stderr_reason(const char *err, char *out, size_t cap)
{
    if (!out || cap == 0)
        return;
    out[0] = '\0';
    if (!err || !*err)
        return;

    const char *start = err;
    if (strncmp(start, "tam-glot:", 9) == 0)
        start += 9;
    while (*start == ' ' || *start == '\t')
        start++;

    size_t len = strlen(start);
    while (len > 0 && (start[len - 1] == '\n' || start[len - 1] == '\r' ||
                       start[len - 1] == ' ' || start[len - 1] == '\t'))
        len--;

    char raw[256];
    if (len >= sizeof(raw))
        len = sizeof(raw) - 1;
    memcpy(raw, start, len);
    raw[len] = '\0';
    tam_render_label(out, cap, (int)(cap > 200 ? 200 : cap - 1), raw);
}

static int read_source_bytes(struct tam_source *s, unsigned char **out_buf,
                             size_t *out_len)
{
    while (s->spool && !s->eof) {
        if (tam_source_pump(s) < 0)
            return -1;
    }
    off_t size = tam_source_size(s);
    if (size < 0) {
        errno = EIO;
        return -1;
    }
    if ((uint64_t)size > VIEW_DOC_MAX_INPUT) {
        errno = EFBIG;
        return -1;
    }
    size_t len = (size_t)size;
    unsigned char *buf = malloc(len > 0 ? len : 1);
    if (!buf) {
        errno = ENOMEM;
        return -1;
    }
    for (size_t i = 0; i < len; i++) {
        int b = tam_source_byte(s, (off_t)i);
        if (b < 0) {
            free(buf);
            errno = EIO;
            return -1;
        }
        buf[i] = (unsigned char)b;
    }
    *out_buf = buf;
    *out_len = len;
    return 0;
}

static void set_no_text_msg(enum view_doc_kind kind, char *msg, size_t msg_cap)
{
    if (kind == VIEW_DOC_PDF)
        snprintf(msg, msg_cap,
                 "No extractable text in this PDF document (it may contain only images).");
    else
        snprintf(msg, msg_cap,
                 "No extractable text in this Word document.");
}

enum view_doc_status view_doc_extract(enum view_doc_kind kind, const char *path,
                                      struct tam_source *s, bool named,
                                      char **out_md, size_t *out_len,
                                      char *msg, size_t msg_cap)
{
    *out_md = NULL;
    *out_len = 0;
    if (msg && msg_cap > 0)
        msg[0] = '\0';

    if (kind == VIEW_DOC_LEGACY_DOC) {
        snprintf(msg, msg_cap,
                 "Legacy .doc Word format is not supported (only .docx Word files are supported).");
        return VIEW_DOC_ERROR;
    }

    const char *fmt = (kind == VIEW_DOC_PDF) ? "pdf" : "docx";
    const char *label = (kind == VIEW_DOC_PDF) ? "PDF" : "Word";

    unsigned char *stdin_buf = NULL;
    size_t stdin_len = 0;
    tam_exec_opts_t opts = {
        .timeout_ms = VIEW_DOC_TIMEOUT_MS,
        .max_output = TAM_RENDER_MAX_INPUT
    };

    const char *argv_file[] = {"tam-glot", "-f", fmt, "-t", "md", "--", path, NULL};
    const char *argv_stdin[] = {"tam-glot", "-f", fmt, "-t", "md", "-", NULL};
    const char *const *argv = argv_file;

    if (!named || !path || !s || s->spool) {
        if (!s || read_source_bytes(s, &stdin_buf, &stdin_len) < 0) {
            if (errno == EFBIG)
                snprintf(msg, msg_cap,
                         "Cannot read %s document: input exceeds 64 MiB.", label);
            else
                snprintf(msg, msg_cap,
                         "Cannot read %s document: %s", label, strerror(errno));
            return VIEW_DOC_ERROR;
        }
        opts.input = stdin_buf;
        opts.input_len = stdin_len;
        argv = argv_stdin;
    }

    tam_exec_result_t res = tam_exec_opts(argv, &opts);
    free(stdin_buf);

    if (res.error == ENOENT || res.exit_code == 127) {
        snprintf(msg, msg_cap,
                 "Cannot read %s document: tam-glot is not installed.", label);
        tam_exec_result_free(&res);
        return VIEW_DOC_UNAVAILABLE;
    }
    if (res.timed_out) {
        snprintf(msg, msg_cap,
                 "Cannot read %s document: tam-glot timed out.", label);
        tam_exec_result_free(&res);
        return VIEW_DOC_ERROR;
    }
    if (res.truncated) {
        snprintf(msg, msg_cap,
                 "Cannot read %s document: extracted text exceeds 16 MiB.", label);
        tam_exec_result_free(&res);
        return VIEW_DOC_ERROR;
    }
    if (res.exit_code != 0) {
        char reason[256];
        extract_stderr_reason(res.stderr_buf, reason, sizeof(reason));
        if (strstr(reason, "document has no extractable text") != NULL) {
            set_no_text_msg(kind, msg, msg_cap);
            tam_exec_result_free(&res);
            return VIEW_DOC_EMPTY;
        }
        if (reason[0])
            snprintf(msg, msg_cap, "Cannot read %s document: %s", label, reason);
        else if (res.error)
            snprintf(msg, msg_cap, "Cannot read %s document: %s", label,
                     strerror(res.error));
        else
            snprintf(msg, msg_cap,
                     "Cannot read %s document (tam-glot exited %d).",
                     label, res.exit_code);
        tam_exec_result_free(&res);
        return VIEW_DOC_ERROR;
    }

    if (!res.stdout_buf || is_blank_text(res.stdout_buf, res.stdout_len)) {
        set_no_text_msg(kind, msg, msg_cap);
        tam_exec_result_free(&res);
        return VIEW_DOC_EMPTY;
    }

    *out_md = res.stdout_buf;
    *out_len = res.stdout_len;
    res.stdout_buf = NULL;
    res.stdout_len = 0;
    tam_exec_result_free(&res);
    return VIEW_DOC_OK;
}

int view_doc_render_buffer(const char *text, size_t len, bool is_markdown,
                           int width, bool ascii, struct tam_source *out,
                           struct tam_render_styles *styles,
                           struct tam_render_links *links,
                           struct tam_render_blocks *blocks,
                           enum tam_render_format *fmt_out)
{
    FILE *tmp = tmpfile();
    if (!tmp)
        return -1;
    if (len > 0 && fwrite(text, 1, len, tmp) != len) {
        int err = errno ? errno : EIO;
        fclose(tmp);
        errno = err;
        return -1;
    }
    if (fflush(tmp) != 0) {
        int err = errno ? errno : EIO;
        fclose(tmp);
        errno = err;
        return -1;
    }
    int fd = fileno(tmp);
    if (fd < 0 || lseek(fd, 0, SEEK_SET) < 0) {
        int err = errno ? errno : EIO;
        fclose(tmp);
        errno = err;
        return -1;
    }

    if (!is_markdown) {
        int rc = tam_source_snapshot(out, fd);
        int err = errno;
        fclose(tmp);
        if (rc == 0 && fmt_out)
            *fmt_out = TAM_RENDER_FORMAT_RAW;
        errno = err;
        return rc;
    }

    struct tam_source raw;
    if (tam_source_open(&raw, fd) < 0) {
        int err = errno;
        fclose(tmp);
        errno = err;
        return -1;
    }
    int rc = blocks
             ? tam_render_source_reader(&raw, "document.md", width, true, out,
                                        styles, links, blocks, fmt_out)
             : tam_render_source(&raw, "document.md", width, ascii, true,
                                 out, styles, links, fmt_out);
    int err = errno;
    tam_source_close(&raw);
    fclose(tmp);
    errno = err;
    return rc;
}
