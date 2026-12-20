# tidy-viewer (tv)

## What it is

- **Category / scope:** tabular-viewer / main (Tier 2 in this report series)
- **Languages:** Rust (core/cli/Python bindings workspace)
- **Principal developer:** Alex Hallam
- **Licence:** Unlicense OR MIT (Cargo metadata; GitHub/Homebrew detection varies)
- **Platform:** Linux, macOS, Windows; Cargo/Homebrew/Debian/AUR/Snap
- **Status:** Maintained; v1.8.93 (2025-08-11), last push Aug 2025 per secondary check
- **Repo:** https://github.com/alexhallam/tv

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — CSV/TSV/PSV/Parquet pretty-printer with column styling, type inference, streaming for large datasets (project claim, unbenchmarked), tibble-inspired display.
- consider — core library + CLI + PyO3 bindings.

**For tam-view:** tam-view: non-interactive pretty-print rung — pipe-friendly table rendering with type-aware styling; tv binary name conflicts with television (packaging trap); Rust core suits old hardware.

tam-view has horizontal chop/scroll and table layout for rendered markup (P2), but no frozen rows/columns, column selection, or sort/filter over tabular data.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/alexhallam/tv
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `tidy-viewer (tv)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/lib.rs/Homebrew; licence expression from Cargo.toml via lib.rs, GitHub shows MIT only — flag discrepancy.
