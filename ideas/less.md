# less

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** C
- **Principal developer:** Mark Nudelman (original author and maintainer)
- **Licence:** GPL-3.0-or-later OR Less License (BSD-style) — elect one and record it before any code reuse; ideas need no election
- **Platform:** Linux, Unix, macOS, Windows
- **Status:** active; installed here as `less 710 (PCRE2 regular expressions)`, verified locally 2026-12-20
- **Repo:** https://github.com/gwsw/less

`less` is the baseline comparator for `tam-view`, not a target to clone: the richer viewer must not regress what `less` does cheaply, and should add modes on top.

## Ideas worth taking

- adopt (P1) — Separate keys for line, half-page, and page motion in both directions, direct line jumps, and repeatable searches. Already in `tam-view`: `j`/`k`, `d`/`u`, Space/`b`, `Ng`/`42g`, `/regex`, `?regex`, `n`/`N` (README KEYS, plans/P01).
- adopt (P1) — Marks (`m<a-z>`, `'<a-z>`, `''` to return) and multiple-file navigation (`:n`, `:p`, `:x`, `:f`). Already in `tam-view` (P01 0.1.0).
- adopt (0.1.0) — Regex search over literal search, named positions, and follow mode (`F`). Already in `tam-view`; follow is Ctrl-C-stoppable and visible (P1/P5).
- consider (0.1.0, already partly held) — Streaming/backward scrolling without reading all input first, and `&` filtering. `tam-view` streams pipes and watches named files, but has no `&` line filter; a filter must show a visible hidden-line count (see angle-grinder.md).
- consider — Header freezing (fixed top lines) for logs/tables. `tam-view` has no frozen header outside rendered tables; see ov.md and csvlens.md.
- consider — OSC 8 hyperlinks and mouse. OSC 8 already held (P04, `--hyperlinks`, omitted on `TERM=linux`/`dumb`); mouse is not held and needs a keyboard-complete path if added.
- consider — `LESSOPEN` preprocessing (see lesspipe.md) and quit-if-one-screen. Quit-at-EOF exists as `-E/--quit-at-eof` (P03) but waiting for `q` at EOF is the deliberate default; changing that default is Fred's call.
- consider — `$LESS` parsing / a documented less-key subset so `PAGER=tam-view` mostly works. Cheap adoption win; full option compatibility is a large promise. Visible “unsupported option” behaviour is the honest subset.

## Things to avoid

- Reject a screen switch as the default (existing note, kept). Keep the selected page visible when returning to the prompt — this is `tam-view`'s founding behaviour (P1).
- Do not promise full `less` key/option compatibility or $LESS semantics silently; document the subset.
- Licence trap: dual GPL-3.0-or-later OR Less License. Study freely; record the elected arm in UPSTREAM.md/COPYRIGHT if code is ever taken. Nothing has been taken.
- Do not regress streaming on pipes (`yes | tam-view`, slow pipes, early quit/SIGPIPE) while adding modes.

## Where to look

- Installed manual and `less --help` on this host (`less 710`); official site/repo above.
- `tam-view` parity surface: README KEYS, plans/P01-text-viewer.md, plans/P03-styling-and-highlighting.md, plans/P05-watch-mode.md.
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `less`; category section in the research report.

## Verification

Behaviour notes describe observed/installed behaviour and the survey row, verified against project packaging in the 2026-12-19 survey. Performance claims unbenchmarked. Implementation in `tam-view` is original.
