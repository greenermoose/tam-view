# navi

## What it is

- **Category / scope:** man-info-viewer / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** denisidoro
- **Licence:** Apache-2.0
- **Platform:** Linux, macOS (terminal, needs fzf or skim)
- **Status:** Maintenance mode (bug fixes only, successor ezlo pointed to); 2.24.0 stable
- **Repo:** https://github.com/denisidoro/navi

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Interactive cheatsheet browser that goes beyond viewing: fuzzy-select a command snippet (via external fzf/skim), fill variables with suggested values, then execute.
- consider — usable as a Ctrl-R-style shell widget.
- consider — cheatsheets downloaded from maintainer repos.

**For tam-view:** Adjacent and a boundary warning: a viewer that executes what it displays is a different trust class — tam-view should keep reading and running visibly separate, with explicit confirmation if it ever offers run-this-example. Fuzzy find over help text is worth copying; external fzf dependency and maintenance mode are not.

tam-view must render man-page overstrike/ANSI correctly as $PAGER/$MANPAGER; replacing man-db/info themselves is not the idea.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/denisidoro/navi
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `navi`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, Rust, Apache-2.0, maintenance-mode notice and fzf/skim design verified from README in search results; developer's full name not verified, GitHub handle used.
