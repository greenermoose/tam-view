# qsv

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Rust (optional Python via PyO3; Luau scripting vendored)
- **Principal developer:** Joel Natividad (datHere)
- **Licence:** MIT OR Unlicense (Cargo metadata; GitHub detection NOASSERTION per secondary analysis)
- **Platform:** Linux, macOS, Windows; Cargo/Homebrew/binaries, multiple binary variants/feature flags
- **Status:** Very active, frequent breaking majors; 16.1.0 (2026-02-15) on crates, repo moved jqnatividad/qsv to dathere/qsv
- **Repo:** https://github.com/dathere/qsv

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Large data-wrangling toolkit (50+ commands): index/slice/analyse/validate/join/enrich CSV/Excel/JSON/Parquet, stats, geocoding, LLM describegpt, fetch per row.
- consider — fork of xsv grown far beyond viewing.

**For tam-view:** tam-view: scope-creep cautionary tale and stats/describe ideas; Luau scripting conflicts with Lua 5.5/5.4 rule (Luau is a Lua dialect, not PUC 5.5/5.4-compatible) — do not adopt its scripting seam; heavy feature-flag binary vs old hardware.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/dathere/qsv
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `qsv`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

PARTIAL: repo move and licence from docs.rs Cargo.toml (repository dathere/qsv) and lib.rs; older links point to jqnatividad/qsv; performance claims project's, unbenchmarked.
