# zless / zcat family (gzip)

## What it is

- **Category / scope:** adjacent-preprocessor / adjacent (Tier 3 in this report series)
- **Languages:** C; shell scripts (zless/zmore wrappers)
- **Principal developer:** Jean-loup Gailly (gzip author); GNU Project / FSF
- **Licence:** GPL-3.0-or-later
- **Platform:** Terminal/pipe; Linux/Unix
- **Status:** Active (gzip 1.15, Jan 2026)
- **Repo:** https://cgit.git.savannah.gnu.org/cgit/gzip.git

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Transparent compressed-file viewing: zcat decompresses to stdout, zless pipes through the pager.
- consider — sibling tools bzless/xzless do the same per format. The original 'viewer should just open .gz' expectation.

**For tam-view:** tam-view must open compressed logs/docs transparently (streaming decompression, no temp-file blowup on old disks) and compose with tail-follow. Adjacent mechanism, not a viewer.

## Things to avoid

- Licence: GPL-3.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://cgit.git.savannah.gnu.org/cgit/gzip.git
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `zless / zcat family (gzip)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/commands via GNU manual and packagers.
