# moins

## What it is

- **Category / scope:** pager-library / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** unknown
- **Licence:** MIT
- **Platform:** Cross-platform Rust (presumed)
- **Status:** dormant (0.1.2)
- **Repo:** none public (crates.io/docs.rs moins 0.1.2; repo not verified in search)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — KISS less-like embeddable pager, single run function + options struct, explicitly refuses syntax highlighting/fancy features.
- consider — content fixed upfront, not async.

**For tam-view:** Anti-model for tam-view richer viewer scope, but useful minimal-core/rescue library contrast.

## Things to avoid

- Status is dormant (0.1.2) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (crates.io/docs.rs moins 0.1.2; repo not verified in search)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `moins`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: docs/lib.rs verified MIT/behaviour; author/repo/platform unverified.
