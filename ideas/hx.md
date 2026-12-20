# hx

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C99
- **Principal developer:** Kevin Pors (krpors)
- **Licence:** MIT
- **Platform:** Linux/POSIX terminal
- **Status:** Maintained/stable small; Alpine 1.0.15
- **Repo:** https://github.com/krpors/hx

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Plain C+POSIX, no curses, ANSI raw mode, kilo-inspired, vim keys, command mode offset jump, grouping/bytes-per-line.

**For tam-view:** For tam-view: Closest old-hardware footprint model: no ncurses dependency, heavily commented C. Name collides with Helix hx and Rust hex hx — trap.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/krpors/hx
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `hx`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/README/licence/author.
