# mdcat

## What it is

- **Category / scope:** markdown-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** Sebastian Wiesner (swsnr)
- **Licence:** MPL-2.0 (some files Apache-2.0)
- **Platform:** Linux, macOS, Windows (terminal; best in iTerm2/WezTerm/kitty/Ghostty)
- **Status:** Original repo archived and explicitly no longer maintained; README points to maintained fork BIRSAx2/mdcat (2.x line in 2026)
- **Repo:** https://github.com/swsnr/mdcat

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — 'cat for CommonMark': renders to the terminal's actual capabilities with a per-terminal feature matrix (basic syntax, syntax highlighting, OSC 8 inline links, inline images, jump marks).
- consider — footnotes/math/task lists via pulldown-cmark.
- consider — argv[0] trick — invoked as mdless it paginates automatically.

**For tam-view:** Capability-matrix thinking is exactly right for tam-last: probe link/image/strikethrough support and fall back visibly instead of emitting broken escapes. The cat-vs-pager argv[0] split is a cheap tam-view/tam-less style trick. Rust+libcurl footprint and MPL file-level copyleft argue for borrowing ideas, not code; original upstream is dead, so do not depend on it.

tam-view already renders Markdown with links, TOC-style headings via anchors, attention line, and link history (P2/P4). Rendered/raw toggle with R exists; navigation extras are the gap.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/swsnr/mdcat
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `mdcat`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: archived status, MPL-2.0 and fork pointer from the swsnr repo README; fork's own status/licence seen only via docs.rs crate metadata, not its repo directly.
