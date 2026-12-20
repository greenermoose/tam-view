# cscope

## What it is

- **Category / scope:** source-viewer-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Joe Steffen (original, Bell Labs); Hans-Bernhard Bröker and Neil Horman (maintainers)
- **Licence:** BSD-3-Clause (some packaging adds GPL-2.0-or-later components)
- **Platform:** Unix/Linux terminal
- **Status:** Dormant/stable; 15.9 (2018)
- **Repo:** https://sourceforge.net/projects/cscope/

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Curses source browser: symbol/definition/caller/callee/text/regex/file queries over prebuilt database, fuzzy C parser, command-line backend mode.

**For tam-view:** Adjacent source navigation: index-then-query with curses UI and scriptable backend is a model if tam-view grows source browsing; stale database problem.

## Things to avoid

- Licence: BSD-3-Clause (some packaging adds GPL-2.0-or-later components) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Dormant/stable; 15.9 (2018) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://sourceforge.net/projects/cscope/
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `cscope`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: licence mix in packaging; repo is SourceForge project page.
