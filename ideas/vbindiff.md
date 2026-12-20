# vbindiff

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C++
- **Principal developer:** Christopher J. Madsen
- **Licence:** GPL-2.0-or-later
- **Platform:** Linux/POSIX ncurses, Windows
- **Status:** Old/stable; 3.0 beta 5, 2017
- **Repo:** https://github.com/madsen/vbindiff

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Visual binary diff: two files hex+ASCII/EBCDIC, differences highlighted, works with large files up to 4 GB per docs.

**For tam-view:** For tam-view: Side-by-side binary diff with EBCDIC pane; 4 GB ceiling is a caution for huge-file design (use 64-bit offsets).

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/madsen/vbindiff
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `vbindiff`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified author/licence/repo via project page/man.
