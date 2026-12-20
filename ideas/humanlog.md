# humanlog

## What it is

- **Category / scope:** log-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** WebScale LLC (humanlogio)
- **Licence:** Apache-2.0 core CLI in repo; official releases include proprietary query-engine code inserted at build time
- **Platform:** Linux/macOS
- **Status:** 0.8.9; maintenance signals mixed in search results
- **Repo:** https://github.com/humanlogio/humanlog

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Reads JSON/logfmt from stdin, pretty-prints colourised human-readable lines, passes through unrecognised lines.
- consider — newer local observability/query features.

**For tam-view:** Adjacent for tam-view: mixed structured/unstructured pass-through is essential behaviour; licence trap — do not ship official binaries assuming Apache-2.0, build from repo or reimplement

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/humanlogio/humanlog
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `humanlog`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/developer/language and proprietary-binary caveat from README search result
