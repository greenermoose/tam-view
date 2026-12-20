# presenterm

## What it is

- **Category / scope:** markdown-viewer / boundary (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** Matias Fontanini
- **Licence:** BSD-2-Clause
- **Platform:** Linux, macOS, Windows (terminal; Arch extra package exists)
- **Status:** Active; v0.16.1 (Feb 2026) with commits since
- **Repo:** https://github.com/mfontanini/presenterm

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Markdown slideshow in the terminal: themes, layout alignment, code highlighting with selective line highlighting, snippet execution in PTYs, images/animated GIFs on kitty/iTerm2/WezTerm/Ghostty/foot, Mermaid/d2/LaTeX/typst rendering, export to PDF/HTML, live reload for authoring.

**For tam-view:** Boundary (presentation, not reading), but its slide model shows a second rendering of the same Markdown source — tam-view could offer a present/reading toggle. Snippet execution inside a viewer is a security/footprint trap to refuse or sandbox explicitly; graphics features again need tam-last capability checks.

tam-view already renders Markdown with links, TOC-style headings via anchors, attention line, and link history (P2/P4). Rendered/raw toggle with R exists; navigation extras are the gap.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/mfontanini/presenterm
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `presenterm`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, Rust, BSD-2-Clause, developer and features verified from GitHub README and package metadata in search results.
