# GHex

## What it is

- **Category / scope:** hex-viewer / boundary (Tier 3 in this report series)
- **Languages:** C (GTK)
- **Principal developer:** Jaka Mocnik (original); GNOME contributors
- **Licence:** GPL-2.0-or-later
- **Platform:** Linux GNOME GUI
- **Status:** Active; GNOME 46-50 series packaging
- **Repo:** https://gitlab.gnome.org/GNOME/ghex

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — GNOME hex editor, libgtkhex widget, hex+ASCII editing, data-type conversion dialog.

**For tam-view:** For tam-view: Boundary GUI; embeddable hex widget (libgtkhex) vs monolith is the architectural lesson for Ta/tam-atom.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.gnome.org/GNOME/ghex
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `GHex`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: language/toolkit from packaging/AppStream, not source audit.
