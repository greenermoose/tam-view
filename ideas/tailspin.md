# tailspin (tspin)

## What it is

- **Category / scope:** log-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** Ben Sadeh
- **Licence:** MIT
- **Platform:** Linux/macOS/Windows/BSD
- **Status:** Active; 7.0.0 (2026-07)
- **Repo:** https://github.com/bensadeh/tailspin

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Zero-config format-agnostic highlighting of dates, numbers, IPs, UUIDs, URLs, severity, key=value etc. via matcher series.
- consider — views/tails any log, delegates paging to less, theme.toml, also a crate.

**For tam-view:** tam-view default highlighting without per-format config; separation of highlighter from pager (less) is a composable seam, but tam-view should not depend on external less behaviour for follow

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/bensadeh/tailspin
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `tailspin (tspin)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/developer/licence/language; highlighting quality/performance unbenchmarked
