# patat

## What it is

- **Category / scope:** markdown-viewer / boundary (Tier 3 in this report series)
- **Languages:** Haskell (on Pandoc)
- **Principal developer:** Jasper Van der Jeugt
- **Licence:** GPL-2.0 (package metadata says GPL-2.0-or-later; Hackage says GPL-2.0-only)
- **Platform:** Linux, macOS (ANSI terminal; Hackage/Homebrew/distro packages)
- **Status:** Maintained slowly; 0.15.2.0, repo activity in 2026
- **Repo:** https://github.com/jaspervdj/patat

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Presentations atop the ANSI terminal using Pandoc's parser, so input can be Markdown, reStructuredText, Org-mode and more.
- consider — fragments/transitions, speaker notes, syntax highlighting, live code evaluation, images via w3m/iTerm2 helpers, works in any ANSI terminal.

**For tam-view:** Boundary slide tool; lesson is reuse of a real document AST (Pandoc) instead of regex rendering, and ANSI-only portability as a floor for tam-view on old hardware. Haskell+Pandoc footprint is far too heavy to ship for this; code evaluation in a viewer is again a trap.

tam-view already renders Markdown with links, TOC-style headings via anchors, attention line, and link history (P2/P4). Rendered/raw toggle with R exists; navigation extras are the gap.

## Things to avoid

- Licence: GPL-2.0 (package metadata says GPL-2.0-or-later; Hackage says GPL-2.0-only) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/jaspervdj/patat
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `patat`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: repo/Haskell/developer verified; licence variant (only vs or-later) conflicts between GitHub/Hackage and distro metadata.
