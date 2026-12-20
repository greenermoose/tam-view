# nvimpager

## What it is

- **Category / scope:** editor-viewer / main (Tier 2 in this report series)
- **Languages:** Shell; Lua/Vimscript configuration (partial)
- **Principal developer:** Lucas Hoffmann (lucc)
- **Licence:** BSD-2-Clause
- **Platform:** Terminal; Linux/Unix, macOS (needs Neovim)
- **Status:** Active (0.14.x packaged 2026)
- **Repo:** https://github.com/lucc/nvimpager

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Turns Neovim into a pager for man pages, git diffs and pipes: strips editor chrome, handles ANSI/manpage formatting, mouse support, quits like a pager. Shows the wrapper/config layer needed to make an editor feel like a viewer (stdin handling, no swap, q to quit).

**For tam-view:** Direct design reference for tam-view-as-mode vs separate program, and for man/diff/pipe entry points in tam-last. LUA FLAG: inherits Neovim's Lua 5.1/LuaJIT interface, conflicting with Fred's Lua 5.5/5.4-compatible rule if its config/plugins are copied.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Lua flavour conflict: this project's Lua is not PUC Lua 5.5/5.4-compatible. Borrow UX, not the binding.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/lucc/nvimpager
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `nvimpager`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence/status verified; exact language split partial.
