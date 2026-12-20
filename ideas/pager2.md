# pager2

## What it is

- **Category / scope:** pager-library / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** unknown (fork maintainer not verified)
- **Licence:** MIT OR Apache-2.0
- **Platform:** Unix-like
- **Status:** active fork (0.6.5, 2026)
- **Repo:** none public (crates.io/docs.rs pager2; repo not verified in search)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — 2025 fork of pager crate at 2022 commit to fix forcing-pager issue, Rust 2024, same external-pager fork model with revival maintenance.

**For tam-view:** Shows external-pager edge cases tam-view richer viewer should test (forcing, notty, NOPAGER).

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (crates.io/docs.rs pager2; repo not verified in search)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pager2`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: lib.rs/docs verified fork/licence; author/repo unverified.
