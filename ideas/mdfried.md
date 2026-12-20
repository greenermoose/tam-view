# mdfried

## What it is

- **Category / scope:** markdown-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** Benjamin Große (benjajaja)
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux, macOS, Windows (terminal; needs graphics protocol for full effect, libchafa)
- **Status:** Active and fast-moving, pre-1.0; 0.22.8 in late 2026
- **Repo:** https://github.com/benjajaja/mdfried

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Richer-than-text Markdown: headings rendered as genuinely bigger text via terminal graphics protocols (kitty text sizing, sixel, iTerm2) with chafa fallback, inline images, search, Mermaid diagrams, open URL or github:owner/repo README directly.

**For tam-view:** Defines the rich end of tam-view's ambition and its trap: big headers/images depend on graphics protocols tam-last may not speak, so tam-view needs a designed text fallback (chafa-style or plain) rather than broken output, and image decoding must be budgeted for old CPUs/GPUs. GPL-3.0 and a large Rust dependency tree argue ideas-only.

tam-view already renders Markdown with links, TOC-style headings via anchors, attention line, and link history (P2/P4). Rendered/raw toggle with R exists; navigation extras are the gap.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/benjajaja/mdfried
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `mdfried`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, Rust, GPL-3.0-or-later and graphics/fallback behaviour verified from README/crate metadata in search results; developer surname spelling varies between sources (Grosse/Große).
