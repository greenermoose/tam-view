# Meld

## What it is

- **Category / scope:** diff-viewer / boundary (Tier 3 in this report series)
- **Languages:** Python (PyGObject/GTK)
- **Principal developer:** GNOME Project (Kai Willadsen et al.)
- **Licence:** GPL-2.0-or-later
- **Platform:** Linux/Windows GUI; macOS lagging
- **Status:** Active; 3.24.x 2026, GTK4 port in progress
- **Repo:** https://gitlab.gnome.org/GNOME/meld

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Visual 2/3-way file/directory/VCS diff and merge, live editing with incremental re-diff, chunk merge actions in gutters.

**For tam-view:** Boundary GUI; live re-diff and gutter actions are ideas, GTK/Python weight and merge-editing scope are not tam-view viewing core.

tam-view has no diff mode. Diff rendering and file navigation over many files are the gap; producing patches is out of scope.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.gnome.org/GNOME/meld
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Meld`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial: principal authors from secondary source.
