# klogg

## What it is

- **Category / scope:** log-viewer / boundary (Tier 3 in this report series)
- **Languages:** C++ / Qt (partial)
- **Principal developer:** Anton Filimonov (variar)
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux/macOS/Windows GUI
- **Status:** Slow; last release 22.06 (2022-06) per search results, repo still present
- **Repo:** https://github.com/variar/klogg

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Fork of glogg (2016): fast search/filter/highlight in very large logs, follow growing file, regex filters, marks.
- consider — memory-mapped-style large-file handling inherited from glogg.

**For tam-view:** Boundary GUI for tam-view: filtered-view + context-lines workflow is the idea; Qt GUI and GPL-3.0 make it bless/reference only, not embed

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not take the GUI/framework footprint as the terminal default; it is a boundary reference for the interaction idea only.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/variar/klogg
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `klogg`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: language/Qt inferred from NOTICE (Qt LGPL) not explicitly verified; release date from secondary comparison
