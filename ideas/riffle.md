# riffle

## What it is

- **Category / scope:** pager-library / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** David Peter (sharkdp)
- **Licence:** MIT/Apache-2.0 (Cargo.toml)
- **Platform:** Cross-platform Rust (presumed)
- **Status:** dormant proof-of-concept (last push 2022)
- **Repo:** https://github.com/sharkdp/riffle

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Proof-of-concept pager-as-library designed for bat integration, PagerHandle API, crossterm-based.
- consider — explicitly not ready for general use.

**For tam-view:** bat's own attempt shows why tam-view richer viewer should be designed library-first if tam-last/file manager embed it.

## Things to avoid

- Status is dormant proof-of-concept (last push 2022) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/sharkdp/riffle
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `riffle`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/docs Cargo licence/author; platform partial.
