# angle-grinder (agrind)

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** rcoh
- **Licence:** MIT
- **Platform:** Linux/macOS prebuilt; other platforms via Cargo
- **Status:** Maintained, slower cadence; v0.19.6 (2025-03-29)
- **Repo:** https://github.com/rcoh/angle-grinder

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Pipeline query language: parse (json/logfmt/split/generic), filter, aggregate count/sum/avg/min/max/percentile/sort, timeslice, live-updating terminal UI over a stream (e.g. tail -F | agrind).

**For tam-view:** tam-view aggregation strip (counts by level/source over time) without full SQL; warn: parse steps silently drop non-matching lines unless nodrop — tam-view must show dropped count visibly

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/rcoh/angle-grinder
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `angle-grinder (agrind)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language; >1M rows/s claim is project's, unbenchmarked; silent-drop behaviour from README summary
