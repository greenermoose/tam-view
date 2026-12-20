# csvlens

## What it is

- **Category / scope:** tabular-viewer / main (Tier 1)
- **Languages:** Rust
- **Principal developer:** Yung Siang Liau
- **Licence:** MIT (per repo; elect/verify at pinned version)
- **Platform:** Linux, macOS, Windows (terminal); in Arch Extra per survey
- **Status:** active per survey
- **Repo:** https://github.com/YS-L/csvlens

“Less for CSV”: the tabular-mode model closest to pager heritage.

## Ideas worth taking

- consider — Frozen headers/columns (`f<n>` freeze columns from the left; header row kept) with horizontal scrolling of wide tables. `tam-view` scrolls/chops horizontally (P1) but freezes nothing; freeze + visible column position is the tabular entry fee (see also pspg.md, ov.md).
- consider — Filter-as-you-type for rows (`&regex`) and columns (`*regex`), plus find-and-highlight (`/regex`, `n`/`N`) reusing pager keys. Filters must show visible counts.
- consider — Row/column/cell selection modes (TAB), sort by selected column (natural sort variant), copy marked rows/cell to clipboard, and print marked rows (with header) or the selected cell to stdout on exit. The exit-to-stdout forms make the viewer composable in scripts — a Tamlinux-shaped idea.
- consider — Delimiter auto-detection (`-d auto`, `-t` TSV), `--columns/--filter/--find` preset regexes, and wrapping toggles (`-S`, `-W`). Presets at launch, toggles in-session, both visible.
- consider — Library-crate split (survey): table mode as a reusable component, not only a command (see minus.md embedding lesson).

## Things to avoid

- Reject sort/filter/aggregate creep toward a spreadsheet/DB tool (visidata.md is the ceiling, not the target); keep to frozen, filtered, selectable viewing.
- Clipboard under Wayland/tam-pane needs its own design and consent surface; do not assume X11 copy semantics.
- Wrap-by-words on wide numeric tables destroys alignment; make it an explicit toggle (csvlens does), never a silent default.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/YS-L/csvlens/main/README.md — full key table (`&`, `*`, `TAB`, `f<n>`, `Ctrl+e` print-marked, `r` reset, `H` help) and delimiter/preset options.
- Survey record: CSV row `csvlens`; companions pspg.md, visidata.md, csview.md, tabview.md, tidy-viewer.md.

## Verification

README inspected 2026-12-20. Not installed here; unbenchmarked.
