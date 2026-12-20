# DuckDB CLI

## What it is

- **Category / scope:** structured-adjacent / boundary (Tier 3 in this report series)
- **Languages:** C++17
- **Principal developer:** DuckDB core team / DuckDB Foundation
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows, Wasm; CLI plus many language clients
- **Status:** Very active; v2.0.1 (2026-11-20)
- **Repo:** https://github.com/duckdb/duckdb

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — In-process analytical SQL engine with standalone CLI: query CSV/Parquet/JSON/Excel files directly in SQL, .mode-style output formats, autocomplete, single dependency-free executable (project claim).

**For tam-view:** tam-view: boundary — SQL-over-files is the power-user escape hatch for tabular viewing, but engine size/startup must be measured on old hardware before any bundling; better as optional external tool tam-view can pipe to.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/duckdb/duckdb
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `DuckDB CLI`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo and duckdb.org client overview; size/performance on old hardware unbenchmarked.
