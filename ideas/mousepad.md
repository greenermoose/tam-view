# Mousepad

## What it is

- **Category / scope:** boundary-gui / boundary (Tier 3 in this report series)
- **Languages:** C (GTK, GtkSourceView)
- **Principal developer:** Xfce project (Nick Schermer and contributors, partial)
- **Licence:** GPL-2.0-or-later
- **Platform:** GUI (GTK/Wayland-X11); Linux/Unix
- **Status:** Active (0.7.0)
- **Repo:** https://gitlab.xfce.org/apps/mousepad

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Simple fast Xfce GUI editor based on Leafpad, GtkSourceView highlighting, plugin provider library. The lightweight-DE default editor.

**For tam-view:** Small-GUI-editor boundary reference for old hardware expectations; GtkSourceView dependency chain is the cost to avoid in tam-view.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.xfce.org/apps/mousepad
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Mousepad`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence verified; principal developer partial.
