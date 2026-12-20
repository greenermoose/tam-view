# ccat

## What it is

- **Category / scope:** cat-pager-hybrid / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Jingwen Owen Ou (jingweno/owenthereal)
- **Licence:** MIT
- **Platform:** Linux, macOS
- **Status:** dormant (1.1.0 AUR, old)
- **Repo:** https://github.com/owenthereal/ccat

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Early colorizing cat, single Go binary, JSON config for colours, few languages, positioned as native-speed Pygments alternative.
- consider — no paging.

**For tam-view:** Shows minimal highlighting-cat scope tam-view richer viewer should exceed; single-binary distribution lesson.

tam-view is a pager first (P1); redirected stdout stays byte-for-byte unless -R/--render is passed. The pipe/TTY contract of the hybrids is the interesting part, not their highlighting alone.

## Things to avoid

- Status is dormant (1.1.0 AUR, old) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/owenthereal/ccat
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `ccat`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/pkg.go.dev MIT; upstream URL in AUR still old jingweno name.
