# GNOME Text Editor

## What it is

- **Category / scope:** boundary-gui / boundary (Tier 3 in this report series)
- **Languages:** C (GTK 4 / libadwaita)
- **Principal developer:** GNOME project (principal developer not verified)
- **Licence:** GPL-3.0-or-later (metadata CC0/CC-BY-SA)
- **Platform:** GUI (GTK4/Wayland); Linux
- **Status:** Active (48/50 line 2025-26)
- **Repo:** https://gitlab.gnome.org/GNOME/gnome-text-editor

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Session-focused simple GUI editor: restores drafts/session, pleasing defaults, minimal chrome. Successor to gedit as GNOME default.

**For tam-view:** Boundary marker for what mainstream GUI users expect (session restore, drafts) — tam-view should note the expectation without importing GTK4/libadwaita weight onto old hardware.

## Things to avoid

- Licence: GPL-3.0-or-later (metadata CC0/CC-BY-SA) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.gnome.org/GNOME/gnome-text-editor
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `GNOME Text Editor`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence/language verified via packagers; principal developer partial.
