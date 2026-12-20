# Neovim (as viewer engine)

## What it is

- **Category / scope:** editor-viewer / boundary (Tier 3 in this report series)
- **Languages:** C; Vimscript; Lua 5.1 via LuaJIT
- **Principal developer:** Thiago de Arruda (founder); Neovim contributors
- **Licence:** Apache-2.0 for new contributions; Vim-derived parts under Vim licence
- **Platform:** Terminal (embeddable in GUIs); Linux/Unix, Windows, macOS
- **Status:** Active (0.12/0.13 line 2026)
- **Repo:** https://github.com/neovim/neovim

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Full modal editor with builtin LSP, tree-sitter highlighting, async jobs and headless/API embedding (msgpack RPC) — the engine behind nvimpager and many pager configs. Richest syntax/structure viewing available in a terminal.

**For tam-view:** Capability ceiling reference only. LUA FLAG (load-bearing): Neovim's permanent Lua interface is 5.1, normally built with LuaJIT (ffi etc.); later Lua dialects explicitly unsupported — directly conflicts with Fred's Lua 5.5/5.4-compatible rule, so do not adopt its plugin/config conventions for tam-view.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Lua flavour conflict: this project's Lua is not PUC Lua 5.5/5.4-compatible. Borrow UX, not the binding.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/neovim/neovim
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Neovim (as viewer engine)`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified Lua 5.1/LuaJIT position from Neovim lua.txt; licence split from repo README.
