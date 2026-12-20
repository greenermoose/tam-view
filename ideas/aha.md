# aha

## What it is

- **Category / scope:** cat-pager-hybrid / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Alexander Matthes (theZiz)
- **Licence:** LGPL-2.0-or-later OR MPL-1.1
- **Platform:** Linux, Unix, macOS
- **Status:** dormant/stable (0.5.1)
- **Repo:** https://github.com/theZiz/aha

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Single C file converting ANSI SGR terminal output to self-contained HTML, no dependencies beyond C compiler/make.

**For tam-view:** Export path for tam-view richer viewer coloured views to HTML for sharing/bug reports; dual-licence choice must be recorded.

tam-view is a pager first (P1); redirected stdout stays byte-for-byte unless -R/--render is passed. The pipe/TTY contract of the hybrids is the interesting part, not their highlighting alone.

## Things to avoid

- Licence: LGPL-2.0-or-later OR MPL-1.1 — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is dormant/stable (0.5.1) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/theZiz/aha
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `aha`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/Arch/Homebrew dual licence; MPL-1.1/GPLv2 incompatibility trap noted in sources.
