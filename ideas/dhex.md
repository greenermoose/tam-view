# dhex

## What it is

- **Category / scope:** hex-viewer / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** Thomas Dettbarn
- **Licence:** GPL-2.0-or-later
- **Platform:** Linux/BSD/macOS/Unix terminal
- **Status:** Stable old; 0.69 (2019-ish tarball), still packaged
- **Repo:** none public (tarball homepage only; no repo verified in this pass)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — ncurses hex editor with two-file diff mode, correlation (best/longest/minimum-difference) to align offset-shifted binaries, search logs, markers, hex calculator.

**For tam-view:** Correlation/alignment before binary diff is the standout idea for firmware/version comparison in tam-view.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (tarball homepage only; no repo verified in this pass)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `dhex`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial/no-repo: no public VCS repo found, only dettus.net tarball homepage; do not invent repo.
