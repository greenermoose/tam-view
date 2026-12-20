# cat / head / tail (GNU coreutils)

## What it is

- **Category / scope:** adjacent-baseline / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** GNU Project / Free Software Foundation
- **Licence:** GPL-3.0-or-later
- **Platform:** Terminal/pipe; Linux/Unix
- **Status:** Active (9.x line 2026)
- **Repo:** https://git.savannah.gnu.org/cgit/coreutils.git

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — The zero-UI baseline: cat dumps whole files, head/tail slice ends, tail -f follows growing files, tac reverses, nl numbers lines. Every richer viewer is judged against 'just cat it' and pipeline composability.

**For tam-view:** tam-view must degrade to this: non-tty stdout, pipe input, tail-follow for logs, and no penalty for small files. Adjacent baseline, not a viewer.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://git.savannah.gnu.org/cgit/coreutils.git
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `cat / head / tail (GNU coreutils)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified commands/licence/repo from GNU manual and project data.
