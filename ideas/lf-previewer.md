# lf previewer

## What it is

- **Category / scope:** embedded-preview / main (Tier 2 in this report series)
- **Languages:** Go; shell previewer scripts (user-supplied)
- **Principal developer:** gokcehan
- **Licence:** MIT
- **Platform:** Terminal; Linux/Unix, macOS, Windows
- **Status:** Active (r42 packaged 2026)
- **Repo:** https://github.com/gokcehan/lf

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Ranger-inspired single Go binary that deliberately has NO builtin pager/editor ('better handled by your pager/editor of choice').
- consider — preview is delegated to a user previewer command receiving file and pane geometry, with sixel image support in recent versions. Server/client architecture, async I/O.

**For tam-view:** Boundary discipline lesson: tam-view should be the blessed preview/pager lf-style tools call, via a documented geometry+file protocol, rather than every Tamlinux tool embedding its own viewer.

tam-view may be embedded as a preview inside file managers. The dispatch contract (input, size, exit codes) is the lesson.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/gokcehan/lf
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `lf previewer`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/non-features; previewer protocol detail partial.
