# grc / grcat

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Python 3
- **Principal developer:** Radovan Garabík
- **Licence:** GPL-2.0-or-later (with author's additional permissive statement, not part of licence)
- **Platform:** Linux/BSD/macOS
- **Status:** Mature/slow; 1.13 (2021) latest in search results
- **Repo:** https://github.com/garabik/grc

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Generic colouriser: plain-text regex rule files per command/log (conf.*), grc wraps commands (grc tail -f ...), grcat is stdin filter.
- consider — many presets.

**For tam-view:** Adjacent for tam-view: user-editable regex rule files are a simple, inspectable alternative to Lua for highlighting; Python startup/throughput on old hardware and GPL rule-file reuse need care

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Licence: GPL-2.0-or-later (with author's additional permissive statement, not part of licence) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/garabik/grc
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `grc / grcat`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/developer/licence/language; additional-clause wording from COPYING summaries
