# Harlequin

## What it is

- **Category / scope:** structured-adjacent / boundary (Tier 3 in this report series)
- **Languages:** Python (Textual TUI, DuckDB/SQLite bundled adapters)
- **Principal developer:** Ted Conbeer
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows; Python 3.10+ (README says 3.9+, metadata disagrees), uv/pip/Homebrew
- **Status:** Very active, beta classifier; v2.18.0 (2026-11-25)
- **Repo:** https://github.com/tconbeer/harlequin

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — SQL IDE in terminal: query editor, catalog browser, results grid, adapter plugins for Postgres/MySQL/BigQuery/etc., companion hsql headless client for agents/automation with read-only/timeout safeguards.

**For tam-view:** tam-view: boundary — results-grid + catalog + editor layout if tam-view ever views SQLite/DuckDB; Textual/Python+DuckDB stack is heavy for old hardware; hsql shows TUI+headless twin design.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/tconbeer/harlequin
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Harlequin`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/pyproject.toml; Python floor discrepancy noted in secondary analysis.
