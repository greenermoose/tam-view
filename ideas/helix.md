# Helix

## What it is

- **Category / scope:** editor-viewer / boundary (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** Helix project (helix-editor); creator rastnik (partial)
- **Licence:** MPL-2.0
- **Platform:** Terminal; Linux, macOS, Windows
- **Status:** Active development; stable 25.07.1 (Jul 2025) with long release gap
- **Repo:** https://github.com/helix-editor/helix

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Kakoune/Neovim-inspired modal editor, selection-first editing, builtin LSP and tree-sitter, no plugin system in stable releases (configuration in TOML). Shows a batteries-included viewer/editor that needs no scripting layer to be rich.

**For tam-view:** Selection-first model and tree-sitter structure are ideas for tam-view navigation; absence of Lua scripting and Rust footprint make it a boundary reference, not a Tamlinux component candidate.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/helix-editor/helix
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Helix`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence/language verified; principal developer partial.
