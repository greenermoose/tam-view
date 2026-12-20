# prettybat (bat-extras)

## What it is

- **Category / scope:** cat-pager-hybrid / adjacent (Tier 3 in this report series)
- **Languages:** Bash
- **Principal developer:** eth-p (bat-extras)
- **Licence:** MIT
- **Platform:** Linux, macOS, BSD
- **Status:** maintained (2024.08.24 release)
- **Repo:** https://github.com/eth-p/bat-extras

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Pretty-prints via external formatters (prettier, shfmt, clang-format, rustfmt, yq) then highlights with bat.
- consider — sibling scripts integrate grep/man/watch/diff.

**For tam-view:** Formatter-before-view pipeline for tam-view richer viewer, with explicit optional-dependency degradation on old installs.

tam-view is a pager first (P1); redirected stdout stays byte-for-byte unless -R/--render is passed. The pipe/TTY contract of the hybrids is the interesting part, not their highlighting alone.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/eth-p/bat-extras
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `prettybat (bat-extras)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/Arch MIT; formatter list from packaging.
