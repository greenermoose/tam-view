# MultiTail

## What it is

- **Category / scope:** log-viewer / main (Tier 2 in this report series)
- **Languages:** C (ncursesw)
- **Principal developer:** Folkert van Heusden
- **Licence:** MIT (current; see verification)
- **Platform:** Linux/BSD/macOS
- **Status:** Active; 7.1.6 in distro results (2026-11)
- **Repo:** https://github.com/folkertvanheusden/multitail

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Multiple windows/panes in one terminal, merge 2+ logfiles, colourise/filter, monitor command output as well as files, scrollback per pane.

**For tam-view:** tam-view multi-source follow: pane-per-source vs merged timeline is a core layout choice; small C/ncurses footprint suits old hardware

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/folkertvanheusden/multitail
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `MultiTail`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: licence history conflict in sources — GPL-2.0 old, Apache-2.0 from 7.0.0 per Gentoo, MIT in current Fedora/FreeBSD/Homebrew; verify LICENSE at pinned version before reuse
