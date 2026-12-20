# hexcurse

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Lonny Gomes; hexcurse-ng fork by prso
- **Licence:** GPL-2.0-or-later (mixed LGPL/GPL files in -ng packaging)
- **Platform:** Linux/BSD/macOS terminal
- **Status:** Original 1.60.0; maintained fork hexcurse-ng 1.70.0 (2025)
- **Repo:** https://github.com/LonnyGomes/hexcurse

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — ncurses hex editor, hex+decimal editing, block devices in -ng fork, search/bookmarks.

**For tam-view:** For tam-view: Decimal pane alongside hex is useful; fork situation shows need to name upstream clearly. ncurses dependency vs hx approach.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-or-later (mixed LGPL/GPL files in -ng packaging) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/LonnyGomes/hexcurse
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `hexcurse`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: which fork Arch ships not verified; licence mix in -ng noted.
