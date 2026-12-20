# hexedit

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Pascal Rigaux (Pixel)
- **Licence:** GPL-2.0-or-later
- **Platform:** Linux/Unix terminal
- **Status:** Stable/old; 1.6 current in packaging
- **Repo:** https://github.com/pixel/hexedit

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Hex+ASCII curses editor, sector mode, maximize, reads file a piece at a time so devices/huge files work, emacs-like modeline.

**For tam-view:** Piece-at-a-time reading for devices/huge files is the load-bearing tam-view design point; sector view for disk images.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/pixel/hexedit
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `hexedit`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified author/licence/repo via man/packaging.
