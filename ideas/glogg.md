# glogg

## What it is

- **Category / scope:** log-viewer / boundary (Tier 3 in this report series)
- **Languages:** C++ / Qt (partial)
- **Principal developer:** Nicolas Bonnefon (nickbnf)
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux/macOS/Windows GUI
- **Status:** Discontinued/less active than klogg fork per search results
- **Repo:** https://github.com/nickbnf/glogg

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Graphical grep+less for long/complex logs: regex search, filter view, follow, large-file scrolling.

**For tam-view:** Historical boundary for tam-view: origin of klogg's search-first filtered view; do not depend on it

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not take the GUI/framework footprint as the terminal default; it is a boundary reference for the interaction idea only.
- Status is Discontinued/less active than klogg fork per search results — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/nickbnf/glogg
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `glogg`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: repo URL from LinuxLinks/NOTICE citation, language not directly verified in search
