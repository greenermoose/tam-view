# pager (Rust crate)

## What it is

- **Category / scope:** pager-library / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** unknown (crate authors not verified)
- **Licence:** MIT OR Apache-2.0
- **Platform:** Unix-like (fork/exec model)
- **Status:** dormant (0.16.1, 2022)
- **Repo:** none public (crates.io/docs.rs pager 0.16.1; repo not verified in search)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Forks process, connects stdout to external $PAGER (fallback more), NOPAGER opt-out, skip-on-notty.
- consider — git-style magic in one setup call.

**For tam-view:** External-pager plumbing tam-view richer viewer must interoperate with; fork model unsuitable as embedded viewer.

## Things to avoid

- Status is dormant (0.16.1, 2022) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (crates.io/docs.rs pager 0.16.1; repo not verified in search)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pager (Rust crate)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: lib.rs/docs verified licence/behaviour; author/repo unverified, do not invent.
