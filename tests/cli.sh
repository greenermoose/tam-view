#!/bin/sh
set -eu
# No test may open a window on the desktop it runs in.
export TAM_UI=tui
unset WAYLAND_DISPLAY
bin=$(realpath "$1")
expected=$2
fixtures_script=$(realpath "$(dirname "$0")/doc-fixtures.lua")
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT HUP INT TERM
cd "$scratch"

test "$("$bin" --version)" = "tam-view $expected"
"$bin" --help > help
grep -F 'Usage: tam-view' help >/dev/null
grep -F -- '--no-watch' help >/dev/null
grep -F -- '--gui' help >/dev/null
grep -F -- '--tui' help >/dev/null
grep -F -- '--overlap N' help >/dev/null
printf 'one\000two\033[2J\r\nthree' > ./-dash
"$bin" --raw -- -dash > output
cmp -- -dash output
"$bin" --overlap 1 -- -dash > output
cmp -- -dash output
"$bin" --overlap=0 -- -dash > output
cmp -- -dash output
for value in '' -1 x 1.5 ' 2' 9999999999999999999999999999999999999999; do
    status=0
    "$bin" "--overlap=$value" -- -dash > output 2> error || status=$?
    test "$status" -eq 2
    grep -F -- '--overlap needs a nonnegative integer' error >/dev/null
done
status=0
"$bin" --overlap > output 2> error || status=$?
test "$status" -eq 2
"$bin" -r -- -dash > output
cmp -- -dash output
"$bin" --no-watch -- -dash > output
cmp -- -dash output
"$bin" - < ./-dash > output
cmp -- -dash output
cat ./-dash | "$bin" > output
cmp -- -dash output
printf 'second\n' > second
cat ./-dash second > both
"$bin" -- -dash second > output
cmp both output

printf '# Heading\n\n* [item](https://tamlinux.org)\n' > sample.md
"$bin" -R --ascii sample.md > md_out
grep -F 'Heading' md_out >/dev/null
grep -F '* item (https://tamlinux.org)' md_out >/dev/null
# Redirected -R defaults to plain text (no ESC bytes, no OSC 8).
if grep -q "$(printf '\033')" md_out; then
    exit 1
fi
# Explicit --color emits ANSI SGR on rendered stdout (still no OSC 8 unless --hyperlinks).
"$bin" -R --ascii --color sample.md > md_color
grep -q "$(printf '\033\[')" md_color
if grep -q "$(printf '\033\]8;;')" md_color; then
    exit 1
fi
# Explicit --hyperlinks emits OSC 8 on redirected -R.
"$bin" -R --ascii --hyperlinks sample.md > md_osc8
grep -q "$(printf '\033\]8;;https://tamlinux.org\033\\\\')" md_osc8
# --no-hyperlinks suppresses OSC 8.
"$bin" -R --ascii --color --no-hyperlinks sample.md > md_noosc8
if grep -q "$(printf '\033\]8;;')" md_noosc8; then
    exit 1
fi
# --no-color and NO_COLOR=1 suppress ANSI SGR.
"$bin" -R --ascii --no-color sample.md > md_nocolor
if grep -q "$(printf '\033')" md_nocolor; then
    exit 1
fi
NO_COLOR=1 "$bin" -R --ascii sample.md > md_envnocolor
if grep -q "$(printf '\033')" md_envnocolor; then
    exit 1
fi

printf 'flowchart TD\nA[One] --> B[Two]\n' > sample.mmd
"$bin" --render --ascii sample.mmd > mmd_out
grep -F '| One |' mmd_out >/dev/null
grep -F '| Two |' mmd_out >/dev/null

printf '<p>&ldquo;hi&rdquo;</p>\n' > sample.html
TERM=dumb "$bin" -R --ascii sample.html > html_out
grep -F '"hi"' html_out >/dev/null

# Stream more than a pipe buffer, pause, then verify the tail reaches the renderer.
"${LUA:-lua}" -e '
    local ffi = require("ffi")
    ffi.cdef("int usleep(unsigned int usec);")
    assert(io.write("# First\n\n", ("line\n"):rep(14000)))
    assert(io.flush())
    assert(ffi.C.usleep(100000) == 0)
    assert(io.write("\nLast paragraph\n"))
' | "$bin" -R --ascii > stream_out
grep -F 'Last paragraph' stream_out >/dev/null

printf '<p>HTML sentinel</p>' | "$bin" -R --ascii > html_stdin
grep -F 'HTML sentinel' html_stdin >/dev/null
if grep -Fq '<p>' html_stdin; then
    exit 1
fi

if "$bin" --invalid 2> error || "$bin" absent 2> error ||
   "$bin" . 2> error || "$bin" one two 2> error; then
    exit 1
fi

# PDF and Word (.docx) document extraction (requires tam-glot on PATH).
"${LUA:-lua}" "$fixtures_script" "$scratch"

# Redirected stdout without -R remains a byte-for-byte copy even for PDF/DOCX.
"$bin" sample.pdf > pdf_raw
cmp sample.pdf pdf_raw
"$bin" sample.docx > docx_raw
cmp sample.docx docx_raw

if command -v tam-glot >/dev/null 2>&1; then
    "$bin" -R --ascii sample.pdf > pdf_out
    grep -F 'Hello from PDF' pdf_out >/dev/null
    grep -F 'Second PDF line' pdf_out >/dev/null

    "$bin" -R --ascii sample.docx > docx_out
    grep -F 'Word Heading' docx_out >/dev/null
    grep -F 'Hello from Word document.' docx_out >/dev/null

    # Piped PDF and Word on stdin.
    cat sample.pdf | "$bin" -R --ascii > pdf_stdin
    grep -F 'Hello from PDF' pdf_stdin >/dev/null
    cat sample.docx | "$bin" -R --ascii > docx_stdin
    grep -F 'Word Heading' docx_stdin >/dev/null

    # Image-only PDF and empty Word report no extractable text and exit 0.
    "$bin" -R --ascii image-only.pdf > scan_out
    grep -F 'No extractable text in this PDF document' scan_out >/dev/null
    "$bin" -R --ascii empty.docx > empty_docx_out
    grep -F 'No extractable text in this Word document' empty_docx_out >/dev/null

    # Damaged PDF, damaged Word, and legacy .doc fail with a clear diagnostic.
    status=0
    "$bin" -R --ascii damaged.pdf > /dev/null 2> err_pdf || status=$?
    test "$status" -eq 1
    grep -F 'Cannot read PDF document:' err_pdf >/dev/null

    status=0
    "$bin" -R --ascii damaged.docx > /dev/null 2> err_docx || status=$?
    test "$status" -eq 1
    grep -F 'Cannot read Word document:' err_docx >/dev/null

    status=0
    "$bin" -R --ascii legacy.doc > /dev/null 2> err_doc || status=$?
    test "$status" -eq 1
    grep -F 'Legacy .doc Word format is not supported' err_doc >/dev/null
fi

# Behavior without tam-glot on PATH.
empty_bin="$scratch/no-glot-bin"
mkdir -p "$empty_bin"
status=0
PATH="$empty_bin" "$bin" -R --ascii sample.pdf > /dev/null 2> err_noglot || status=$?
test "$status" -eq 1
grep -F 'tam-glot is not installed' err_noglot >/dev/null

printf 'CLI: ok\n'
