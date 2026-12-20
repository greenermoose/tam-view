# hl

## What it is

- **Category / scope:** log-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** Pavel Ivanov (pamburus)
- **Licence:** MIT
- **Platform:** Linux/macOS/Windows
- **Status:** Active; v0.36.8 in search results (2026-12)
- **Repo:** https://github.com/pamburus/hl

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — JSON/logfmt to human-readable layout, filtering/querying structured fields, follow mode, themes.
- consider — positions itself vs humanlog/fblog on speed (project claim).

**For tam-view:** tam-view structured-log mode: field-aware rendering/filtering rather than raw lines; Rust binary size/startup on old hardware to budget

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/pamburus/hl
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `hl`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/developer/licence/language; speed claims are project's, unbenchmarked here
