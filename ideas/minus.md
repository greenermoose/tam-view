# minus

## What it is

- **Category / scope:** pager-library / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** Arijit Dey
- **Licence:** MIT OR Apache-2.0
- **Platform:** Linux, macOS, Windows (Rust)
- **Status:** active (5.8.0 docs)
- **Repo:** https://github.com/arijit79/minus

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Asynchronous embeddable pager: data and config fed while running, feature-selected compactness, runtime keybinding changes, used as jj :builtin pager.
- consider — born for Pijul cross-platform need.

**For tam-view:** Async updating model for tam-view richer viewer following logs/streams and embedding in other Tamlinux tools; Rust dependency decision.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/arijit79/minus
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `minus`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified docs.rs licence/author/repo.
