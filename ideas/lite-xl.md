# Lite XL

## What it is

- **Category / scope:** boundary-gui / boundary (Tier 3 in this report series)
- **Languages:** Lua 5.4; C (SDL2 core)
- **Principal developer:** lite-xl project (derived from rxi's lite)
- **Licence:** MIT
- **Platform:** GUI (SDL2, incl. Wayland); Linux, Windows, macOS
- **Status:** Active (2.1.x)
- **Repo:** https://github.com/lite-xl/lite-xl

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Lightweight GUI editor written mostly in Lua on a small C/SDL2 core: practical, pretty, small, fast, easy to modify.
- consider — plugins/themes/keybindings all Lua modules. Under-5MB class editor.

**For tam-view:** Proof a Lua-first rich text UI can stay small — relevant if tam-view ever gets a tam-pane-native graphical face. LUA: builds against Lua 5.4 (some packagers pin >=5.4 <5.5), so scripts are 5.4-style compatible with Fred's rule; 5.5 runtime unverified.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/lite-xl/lite-xl
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Lite XL`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence/Lua 5.4 requirement verified from README/packagers.
