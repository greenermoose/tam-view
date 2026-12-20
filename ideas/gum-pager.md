# gum pager

## What it is

- **Category / scope:** general-pager / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Charmbracelet, Inc.
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows, BSD
- **Status:** active (2.0.2, 2026)
- **Repo:** https://github.com/charmbracelet/gum

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Pager as one composable shell-script widget among choose/input/filter/table, with line numbers and customizable viewport, no Go code needed by script authors.

**For tam-view:** tam-view richer viewer as scriptable widget for tam-clam/shell scripts, not only interactive $PAGER; Go/Bubble Tea footprint to budget.

tam-view already pages files/pipes on the primary screen, with line/half-page/page motion, POSIX regex search, marks, horizontal chop/scroll, follow/watch (P1/P5), and leaves the last page visible. Ideas above that duplicate that are parity, not new work.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/charmbracelet/gum
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `gum pager`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/README MIT/Go.
