# rainfrog

## What it is

- **Category / scope:** structured-adjacent / boundary (Tier 3 in this report series)
- **Languages:** Rust (Ratatui)
- **Principal developer:** achristmascarl (Carl; handle from Cargo authors)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows, Termux; Cargo/Homebrew/pacman
- **Status:** Active beta, breaking changes expected; v0.4.7 current Dec 2026
- **Repo:** https://github.com/achristmascarl/rainfrog

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Lightweight database TUI: schema/table browser, vim-style query editor with history/favourites as .sql files, CSV export, tiered support (Postgres tier 1.
- consider — MySQL/SQLite/Redshift/DuckDB tier 2.
- consider — Oracle tier 3), explicit not-for-production-write warning.

**For tam-view:** tam-view: boundary — Ratatui single-binary DB browsing is the old-hardware-friendlier contrast to Harlequin; tiered-support honesty and write-access warning are UX lessons; Wayland clipboard yank limitation noted in README issues.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/achristmascarl/rainfrog
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `rainfrog`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/docs.rs Cargo.toml/Homebrew; developer full name not verified.
