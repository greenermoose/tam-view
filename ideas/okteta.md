# Okteta

## What it is

- **Category / scope:** hex-viewer / boundary (Tier 3 in this report series)
- **Languages:** C++ (Qt/KF)
- **Principal developer:** Friedrich W. H. Kossebau; KDE contributors
- **Licence:** (GPL-2.0-only OR GPL-3.0-only) AND (LGPL-2.1-only OR LGPL-3.0-only) AND GFDL-1.2-only per Alpine
- **Platform:** Linux KDE GUI
- **Status:** Active; 0.26.29 in 2026 packaging
- **Repo:** none public (exact invent.kde.org path not verified in this pass)

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — KDE hex editor, many 8-bit encodings/EBCDIC, bookmarks, structures tool (not yet Qt6/KF6), KParts component.

**For tam-view:** For tam-view: Boundary GUI; encoding breadth and component embedding relevant, Qt/KF weight wrong for old hardware.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: (GPL-2.0-only OR GPL-3.0-only) AND (LGPL-2.1-only OR LGPL-3.0-only) AND GFDL-1.2-only per Alpine — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not take the GUI/framework footprint as the terminal default; it is a boundary reference for the interaction idea only.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: none public (exact invent.kde.org path not verified in this pass)
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Okteta`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial/no-repo: exact invent.kde.org path not verified in results, left blank rather than guessed; licence from Alpine.
