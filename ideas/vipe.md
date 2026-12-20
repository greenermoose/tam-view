# vipe (moreutils)

## What it is

- **Category / scope:** general-pager / adjacent (Tier 3 in this report series)
- **Languages:** Perl (presumed)
- **Principal developer:** Joey Hess
- **Licence:** GPL-2.0-or-later (moreutils mixed; vipe GPL)
- **Platform:** Linux, Unix, macOS
- **Status:** active as part of moreutils (0.70)
- **Repo:** https://joeyh.name/code/moreutils/

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Inserts editor into middle of pipeline: view/edit piped data, then continue downstream.
- consider — suffix option for syntax detection.

**For tam-view:** Edit-in-pipe escape hatch for tam-view richer viewer: view, optionally edit copy, emit downstream without mutating original by surprise.

tam-view already pages files/pipes on the primary screen, with line/half-page/page motion, POSIX regex search, marks, horizontal chop/scroll, follow/watch (P1/P5), and leaves the last page visible. Ideas above that duplicate that are parity, not new work.

## Things to avoid

- Licence: GPL-2.0-or-later (moreutils mixed; vipe GPL) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://joeyh.name/code/moreutils/
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `vipe (moreutils)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: man/Homebrew verified author/licence; language and exact GPL version for vipe not opened.
