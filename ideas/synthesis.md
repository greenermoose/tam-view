# Synthesis — best ideas for tam-view from the viewer survey

This file gathers, by topic, the best ideas from the one-file-per-program
notes in this directory. It is the place to start (`README-ideas`).
Verdicts here are **proposals for Fred**, not recorded decisions; the
dated market snapshot behind them is
[linux-text-file-viewers-research-2026-12-19.md](linux-text-file-viewers-research-2026-12-19.md)
with its spreadsheet
[linux-text-file-viewers-2026-12-19.csv](linux-text-file-viewers-2026-12-19.csv)
(160 programs: 72 main, 31 boundary, 57 adjacent).

`tam-view` today (0.4.11, plans P01–P05) is a C17 pager on `libtam`:
primary-screen paging that leaves the last page visible, line/half-page/
page motion, POSIX regex search, marks, `:n/:p/:x/:f` multi-file,
horizontal chop/scroll, watch-by-default plus `F` follow, Markdown/HTML/
Mermaid rendering with a raw `R` toggle, ANSI sidecar styling, OSC 8
links with back-history and a `g` guide. Ideas below marked **held** are
already in that surface; the rest are gaps, graded by the per-program
notes. Centre of gravity, per Fred (2026-12-19): a **richer viewer, not
merely a faithful less clone**; structured-data and hex viewers are
confirmed main scope, log viewers main by default.

## 1. Modes over one text object, visibly labelled

The strongest single lesson: one viewer, several modes over the same
document, with the mode always visible.

- Plain/streaming pager retained as the floor — [less](less.md),
  [more](more.md), [glimpse](glimpse.md), [page (spaceavenue)](page-spaceavenue.md)
- Structured tree — [jless](jless.md), [fx](fx.md), [vy](vy.md)
- Table — [csvlens](csvlens.md), [pspg](pspg.md)
- Log timeline — [lnav](lnav.md), [journalctl](journalctl.md)
- Hex — [hexyl](hexyl.md), [heh](heh.md)
- Diff — [delta](delta.md), [diffnav](diffnav.md), [difftastic](difftastic.md)
- Rendered document — [glow](glow.md), [frogmouth](frogmouth.md) (held: P2/P4)

Shared across modes: search, marks, folding, the footer
(`<path> | L<n> <top>-<bot>/<total>`, held P4), and Emacs view-mode’s
return-to-where-you-were exit semantics ([emacs-view-mode](emacs-view-mode.md)).
Never make the user remember which mode, filter, or file they are in —
Fred’s visible-tags preference, from [more-original-1978](more-original-1978.md)’s
visible `--More--` prompt replacing cr3’s bell ([cr3](cr3.md)).

## 2. Streaming stdin vs seekable files are different problems

Design both, with a stated budget per mode (indexed when, at what RSS,
how it degrades).

- In-place reading of regular files — [glimpse](glimpse.md)
- Lazy newline indexing / chunking — [page (spaceavenue)](page-spaceavenue.md)
- Larger-than-memory opening — [ov](ov.md)
- Caution: whole-input loading (vy) — [vy](vy.md); tree modes must fall
  back to line mode on huge/NDJSON-streaming input ([jless](jless.md))
- Baseline honesty: pipes, slow producers, early quit/SIGPIPE must keep
  working exactly as `less`/`tail` users expect ([less](less.md),
  [tail-f](tail-f.md))

## 3. Follow mode as a first-class, labelled state

- Rotation semantics named explicitly: follow-by-descriptor vs
  follow-by-name with retry — [tail-f](tail-f.md) (held in substance by
  watch, P5)
- Rename/new-file following, directory discovery — [lnav](lnav.md)
- Follow/watch/exec modes — [ov](ov.md); async feed-while-running —
  [minus](minus.md); persistent per-workspace server — [ovcs](ovcs.md)
- Always visible: following/paused state, new-line counts, and an
  error/warning index with jump keys ([lnav](lnav.md))

## 4. Search, highlight, filter, fold — with visible counts

- Regex search, repeat/reverse — held (P1/P3); multi-colour concurrent
  highlights — [ov](ov.md)
- Incremental `&` filtering — [less](less.md), [moor](moor.md),
  [csvlens](csvlens.md)
- Filter/fold must show how many lines are hidden, filtered, or dropped.
  Negative lesson: angle-grinder’s silent parse drops —
  [angle-grinder](angle-grinder.md)
- Folding as the shared mechanism (structured, markdown, diff) —
  [jless](jless.md), [frogmouth](frogmouth.md)

## 5. Structure and tables need freeze panes and selection

- Frozen header lines/columns — [ov](ov.md), [csvlens](csvlens.md),
  [pspg](pspg.md)
- Column mode / column rainbow — [ov](ov.md)
- Row/column/cell selection, clipboard, and print-marked/-cell-to-stdout
  on exit — [csvlens](csvlens.md), [pspg](pspg.md) (Wayland clipboard
  under tam-pane needs its own design)
- Sort/filter/aggregate only where cheap: [visidata](visidata.md) is the
  richness ceiling, not the default

## 6. Wrapping, horizontal scroll, endless lines, OSC 8 across reflow

- Left/right scrolling and split windows — [most](most.md)
- Single-endless-line handling; OSC 8 links preserved across wrap while
  other control sequences are dropped — [glimpse](glimpse.md)
  (policy **adopt**; sanitisation held P3, OSC 8 held P4)
- Per-terminal capability matrix with designed text fallback —
  [mdcat](mdcat.md), [glow](glow.md); `TERM=linux`/`dumb` behaviour held

## 7. ANSI/OSC 8, hostile input, and encoding

- A stated pass/sanitise/render policy per source (file, pipe, log,
  archive member) — [glimpse](glimpse.md), [less](less.md)
- Man-page overstrike handled natively, no `col -b` preprocessing step —
  [col-b](col-b.md)
- Encoding detection/transcoding, including mixed encodings in one
  document, shown visibly with override — [lv](lv.md) (**adopt** the
  lesson; `tam-view` must not assume UTF-8 only)
- Binary detection before display; non-printable view as an explicit
  toggle only — [bat](bat.md), [hexyl](hexyl.md)

## 8. Syntax highlighting is a budget, not an assumption

- Zero-config highlighting by default — [moor](moor.md) (Chroma,
  [chroma](chroma.md)); `bat` syntect model — [bat](bat.md)
- Separate highlighter from pager so each degrades alone —
  [tailspin](tailspin.md), [grc](grc.md), [ccze](ccze.md)
- Needs size/line-length cutoffs, incremental or viewport-only
  highlighting, and a visibly-plain fallback; measure before promising.
  `tam-view` highlights rendered markup and search hits today (P3
  sidecar spans); general source highlighting is the gap.
- Structural parsing cost warning — [difftastic](difftastic.md)

## 9. Multiple files/buffers, marks, history, TOC

- Marks and multi-file lists — held (P1); file-tree pane over a document
  pane — [diffnav](diffnav.md)
- TOC sidebar from headings, back/forward history, bookmarks —
  [frogmouth](frogmouth.md); link history held (P4)
- Merged multi-source timeline vs pane-per-source is an open layout
  choice — [lnav](lnav.md) vs [multitail](multitail.md)
- Persistent viewer receiving many pipes (per window set) —
  [ovcs](ovcs.md), [gum-pager](gum-pager.md)

## 10. Preprocessing dispatch and the Lua seam

- Keep the pager dumb; dispatch by type/magic to external renderers,
  recursively into archives/compression, fail-soft to plain text —
  [lesspipe](lesspipe.md) (**adopt** the architecture)
- The same contract at the file-manager layer, with sized output and
  cache/redraw exit codes — [ranger-scope-sh](ranger-scope-sh.md),
  [mcview](mcview.md), [lf-previewer](lf-previewer.md),
  [vifm-view](vifm-view.md)
- Lua form of the dispatch — [yazi-preview](yazi-preview.md) (Lua 5.4
  plugins). Tamlinux form: PUC Lua 5.5 written 5.4-compatible,
  sandboxed, with `--print-lua`-style transparency —
  [fblog](fblog.md) (UX yes, its LuaJIT/mlua binding no)
- Flagged Lua conflicts: Neovim/nvimpager LuaJIT 5.1 —
  [nvimpager](nvimpager.md), [page-i60r](page-i60r.md); qsv Luau —
  [qsv](qsv.md); fx JavaScript (borrow UX, use Lua) — [fx](fx.md)
- Hex format descriptions in the ImHex Pattern-Language shape, as
  sandboxed Lua descriptions with plain-hex fallback — [imhex](imhex.md),
  [heh](heh.md)
- Pipe-out and edit-in-pipe as explicit, safe actions —
  [vipe](vipe.md), [csvlens](csvlens.md); never silent exec from log/file
  content ([swatchdog](swatchdog.md) warning)

## 11. Mouse and accessibility

- Mouse support with a keyboard-complete path for every action —
  [less](less.md), [ov](ov.md), [pspg](pspg.md), [frogmouth](frogmouth.md)
- Plain-when-piped and designed text fallbacks are accessibility
  features, not afterthoughts — [bat](bat.md), [chafa](chafa.md)

## 12. Old-hardware budgets, stated per mode

Small C tools ([pspg](pspg.md), [mandoc](mandoc.md), [lowdown](lowdown.md),
[md4c](md4c.md), [hexedit](hexedit.md), [less](less.md)) and single-binary
Rust/Go tools ([moor](moor.md), [ov](ov.md), [jless](jless.md),
[csvlens](csvlens.md), [hexyl](hexyl.md), [delta](delta.md)) are plausible
defaults or close models. Python/Textual ([frogmouth](frogmouth.md),
[visidata](visidata.md), [rich-cli](rich-cli.md)), Electron
([vscode](vscode.md)), Qt/KDE GUI ([ghex](ghex.md), [okteta](okteta.md),
[klogg](klogg.md)), and tree-sitter bundles ([difftastic](difftastic.md))
are idea sources only. Binary size, RSS, startup, huge-file behaviour,
highlighting cutoff, and graphics fallback must be stated per mode and
measured on Fred’s oldest machine; nothing in the survey was
benchmarked.

## 13. The $PAGER / man-page contract — floor to evaluate

Cheapest first ([less](less.md), [bat](bat.md),
[page (spaceavenue)](page-spaceavenue.md)):

1. Plain when piped, paged only on a TTY — near-zero cost (held for
   redirected stdout already).
2. Quit-if-one-screen for interactive use — held as opt-in
   `-E/--quit-at-eof`; making it the default is Fred’s decision.
3. ANSI colour and man-page overstrike handling as `$PAGER`/`$MANPAGER`.
4. A documented `$LESS` subset with visible “unsupported option”
   behaviour — not full less compatibility.

## Closest comparators to beat

[less](less.md) (floor) · [moor](moor.md) · [ov](ov.md) · [lnav](lnav.md) ·
[jless](jless.md) + [fx](fx.md)/[vy](vy.md) · [csvlens](csvlens.md) +
[pspg](pspg.md) · [glow](glow.md) + [frogmouth](frogmouth.md) ·
[hexyl](hexyl.md) + [heh](heh.md) + [imhex](imhex.md) ·
[delta](delta.md) + [diffnav](diffnav.md) ·
[mcview](mcview.md) / [ranger-scope-sh](ranger-scope-sh.md) /
[yazi-preview](yazi-preview.md)

## Licence posture (summary)

GPL rows are idea sources unless Fred accepts copyleft for that
component. Standing traps, recorded per-file: less dual licence
([less](less.md)), moor NOASSERTION detection ([moor](moor.md)),
humanlog proprietary code in official binaries ([humanlog](humanlog.md)),
Poppler GPL/subprocess-only ([pdftotext](pdftotext.md)), VS Code
product-vs-Code-OSS ([vscode](vscode.md)), util-linux mixed per-file
licences ([more](more.md), [tail-f](tail-f.md)). No code has been taken;
`UPSTREAM.md` is unchanged by this work.

## Open questions for Fred (carried from the 2026-12-19 survey)

1. Must-not-miss / ruled-out programs? (None specified yet.)
2. Log viewers confirmed main scope — keep, or move to boundary?
3. Which modes are in a first richer-viewer version — plain + structured
   + hex, or log/table/markdown/diff as well — and which stay separate
   tools that pipe in?
4. $PAGER contract: the four-point floor above, fuller less
   compatibility, or none?
5. Preprocessing dispatch: Lua table composing with tam-glot, and what
   hostile-file policy for external converters?
6. Highlighting engine and budget: viewport-only with cutoffs, which
   grammar set, what shows when highlighting is skipped?
7. Persistent server per window set vs one-shot pager, or both?
8. GUI boundary: a Tamlinux GUI sibling, or terminal-only in tam-last?
9. Editing: strictly read-only (hex included), explicit edit mode, or
   hand off to an editor ([vipe](vipe.md) shape)?

