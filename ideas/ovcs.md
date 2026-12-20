# ovcs

## What it is

- **Category / scope:** general-pager / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Noboru Saito (noborus)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows (Go)
- **Status:** active (0.17.0 packaged)
- **Repo:** https://github.com/noborus/ovcs

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Client/server split for ov: start server once, pipe many commands (ls, psql, mysql) into same viewer, useful with tmux as SQL client.

**For tam-view:** Persistent tam-view richer viewer server per workspace/set could receive pipes from many tam-last windows without reopening.

tam-view already pages files/pipes on the primary screen, with line/half-page/page motion, POSIX regex search, marks, horizontal chop/scroll, follow/watch (P1/P5), and leaves the last page visible. Ideas above that duplicate that are parity, not new work.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/noborus/ovcs
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `ovcs`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/AUR MIT and usage.
