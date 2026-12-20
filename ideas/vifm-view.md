# vifm :view / preview

## What it is

- **Category / scope:** embedded-preview / main (Tier 2 in this report series)
- **Languages:** C
- **Principal developer:** vifm project (principal developer not verified)
- **Licence:** GPL-2.0-or-later
- **Platform:** Terminal; Linux/Unix, macOS, Windows
- **Status:** Active (0.14.5 / 0.15 docs 2026)
- **Repo:** https://github.com/vifm/vifm

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Vim-like curses file manager with quick-view similar to Midnight Commander, :view command, preview mode with external previewers, miller columns, and view mode ruler. Shows modal file-manager/viewer integration with registers, marks and command ranges.

**For tam-view:** Modal consistency between file manager and viewer is relevant if tam-view shares keys with Tamlinux file tools; C implementation is old-hardware friendly. Optional Lua support/version not verified — do not assume compatibility.

tam-view may be embedded as a preview inside file managers. The dispatch contract (input, size, exit codes) is the lesson.

## Things to avoid

- Licence: GPL-2.0-or-later — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/vifm/vifm
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `vifm :view / preview`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence/status verified; principal developer and any Lua version partial/unverified.
