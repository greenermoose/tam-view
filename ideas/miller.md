# Miller (mlr)

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Go (zero runtime dependencies)
- **Principal developer:** John Kerl
- **Licence:** BSD-2-Clause (LICENSE.txt adds contributor-not-employer paragraph)
- **Platform:** Linux, macOS, Windows; single binary, many package managers
- **Status:** Very active; v6.24.0 (2026-12-06) per secondary check
- **Repo:** https://github.com/johnkerl/miller

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Awk/sed/cut/join/sort for named-field data: CSV/TSV/JSON/JSON Lines/YAML and more, chained verbs, insertion-ordered hash-map records, tabular pretty-print and Markdown output, streaming larger-than-RAM (project claim).

**For tam-view:** tam-view: named-fields-not-positions and format-conversion matrix are core structured-viewing lessons; verb chaining is an alternative query model to jq/Lua; single Go binary suits old hardware.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/johnkerl/miller
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Miller (mlr)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo README/pkg.go.dev; latest version from secondary Repo Radar.
