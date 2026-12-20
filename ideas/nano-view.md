# nano --view (-v)

## What it is

- **Category / scope:** editor-viewer / main (Tier 2 in this report series)
- **Languages:** C (partial)
- **Principal developer:** Chris Allegretta (originator); Benno Schulenberg (maintainer); GNU nano project
- **Licence:** GPL-3.0-or-later (except two BSD-licensed BusyBox-derived functions)
- **Platform:** Terminal; Linux/Unix
- **Status:** Active (8.x/9.x manuals seen 2026)
- **Repo:** https://git.savannah.gnu.org/cgit/nano.git

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Friendly Pico-style editor with a read-only flag that still allows opening other files for viewing unless --restricted is also given.
- consider — on-screen shortcut bar teaches keys. Proof a non-modal, discoverable viewer mode works for non-experts.

**For tam-view:** Discoverability lesson for tam-view on old laptops for new users: visible key hints, no modal prerequisite, restricted mode for kiosk/rescue use. Not a syntax/structure model.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Licence: GPL-3.0-or-later (except two BSD-licensed BusyBox-derived functions) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://git.savannah.gnu.org/cgit/nano.git
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `nano --view (-v)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

--view semantics and licence verified; language/principal detail partial.
