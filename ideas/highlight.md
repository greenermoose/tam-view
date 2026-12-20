# Highlight (André Simon)

## What it is

- **Category / scope:** adjacent-preprocessor / adjacent (Tier 3 in this report series)
- **Languages:** C++; Lua language-definition/theme/plugin scripts
- **Principal developer:** André Simon (saalen)
- **Licence:** GPL-3.0-or-later (some packagers say GPL-3.0-only)
- **Platform:** Terminal/pipe, GUI, library; Linux/Unix, Windows, macOS
- **Status:** Active (4.22, 2026)
- **Repo:** https://gitlab.com/saalen/highlight

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Source-to-formatted-text converter (ANSI, HTML, RTF, LaTeX, SVG...) for 200+ languages where language definitions, themes and plugins are Lua scripts, not hardcoded tables.
- consider — GNU source-highlight compatibility mode.
- consider — CLI, GUI and library builds.

**For tam-view:** Closest preprocessor kin to Fred's Lua approach: data-driven Lua lexers/themes tam-view could learn from. LUA FLAG: embedded Lua version not verified in this pass and LuaJIT builds exist in the ecosystem — check Arch build before assuming 5.4/5.5 script compatibility.

## Things to avoid

- Licence: GPL-3.0-or-later (some packagers say GPL-3.0-only) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Lua flavour conflict: this project's Lua is not PUC Lua 5.5/5.4-compatible. Borrow UX, not the binding.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://gitlab.com/saalen/highlight
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Highlight (André Simon)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/dev/licence verified; Lua version and licence -only/-or-later detail partial.
