# col -b

## What it is

- **Category / scope:** historical-pager / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Michael Rendell (BSD col); util-linux maintainers
- **Licence:** BSD-4-Clause-UC (man page header)
- **Platform:** AT&T V6 Unix origin; Linux/Unix today
- **Status:** active legacy in util-linux/bsdextrautils
- **Repo:** https://github.com/util-linux/util-linux

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Filters reverse/half-reverse line feeds and backspaces from nroff/man output so text pages/searches correctly.
- consider — -b strips backspaces, classic man|col -b pipeline.

**For tam-view:** tam-view richer viewer must handle overstrike/backspace man-page encoding natively instead of requiring col preprocessing.

## Things to avoid

- Status is active legacy in util-linux/bsdextrautils — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/util-linux/util-linux
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `col -b`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified man history/licence header; code licence may differ per file, partial.
