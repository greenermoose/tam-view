# slides

## What it is

- **Category / scope:** markdown-viewer / boundary (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Maas Lalani
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows (terminal)
- **Status:** Mature/slow; v0.9.0 (2022) is latest release with occasional commits since (2026)
- **Repo:** https://github.com/maaslalani/slides

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Minimal Markdown slides separated by ---, keyboard navigation, regex search across the deck, live reload, code-block execution, themes, stdin input, and 'slides serve' hosting a deck over SSH so viewers need nothing installed.

**For tam-view:** Boundary, but the SSH-serve idea and search-across-document are transferable to tam-view (share a document view; search beyond the visible page). No images/export by design — a reminder that a deliberately small viewer can be finished; Go binary size still counts on old hardware.

tam-view already renders Markdown with links, TOC-style headings via anchors, attention line, and link history (P2/P4). Rendered/raw toggle with R exists; navigation extras are the gap.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/maaslalani/slides
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `slides`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, Go, MIT, developer and release state verified from GitHub README and package metadata in search results.
