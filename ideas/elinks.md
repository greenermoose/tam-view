# ELinks

## What it is

- **Category / scope:** boundary-text-browser / boundary (Tier 3 in this report series)
- **Languages:** C; C++ (JavaScript support); optional Lua/Perl/Python/Ruby/Guile scripting
- **Principal developer:** Witold Filipczyk (rkd77, current developer); Petr Baudiš, Jonas Fonseca (original authors)
- **Licence:** GPL-2.0-only (packagers also list GPL-3.0-or-later/MIT/MPL-1.1 components)
- **Platform:** Terminal; Linux/Unix, Windows, DOS
- **Status:** Active (0.20.1.1, Dec 2026)
- **Repo:** https://github.com/rkd77/elinks

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Feature-rich text browser forked from Links: tabs, tables, CSS, many protocols (HTTP, FTP, Gemini, Gopher...), scripting hooks that can rewrite URLs/automate, optional ECMAScript. The felinks fork became canonical ELinks in 2020 with original author's permission.

**For tam-view:** Scriptable document rendering hooks are an idea for tam-view preprocessors. LUA FLAG: Lua support is build-time selectable across 5.1-5.5 and historically LuaJIT (--with-luapkg=luajit) — version depends on distro build, verify before assuming 5.4/5.5.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Licence: GPL-2.0-only (packagers also list GPL-3.0-or-later/MIT/MPL-1.1 components) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Status is Active (0.20.1.1, Dec 2026) — do not depend on upstream fixes; any lesson must be reimplemented and re-verified locally.
- Lua flavour conflict: this project's Lua is not PUC Lua 5.5/5.4-compatible. Borrow UX, not the binding.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/rkd77/elinks
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `ELinks`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/status/scripting verified; exact licence composition partial (sources differ).
