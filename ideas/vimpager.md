# vimpager

## What it is

- **Category / scope:** editor-viewer / main (Tier 2 in this report series)
- **Languages:** Shell; Vimscript (partial)
- **Principal developer:** Rafael Kitover (rkitover)
- **Licence:** BSD-2-Clause (GitHub licence detection NOASSERTION; packagers say BSD-2-Clause)
- **Platform:** Terminal; Linux/Unix, macOS (needs Vim)
- **Status:** Maintained but slow-moving (2.06 line)
- **Repo:** https://github.com/rkitover/vimpager

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Older Vim-as-PAGER wrapper with less-like keybindings (less.sh emulation) on top of Vim syntax highlighting.
- consider — can also drive Neovim in some flavours. Demonstrates pager keymap compatibility as a migration bridge.

**For tam-view:** Less-key compatibility layer idea for tam-view so less muscle memory works on day one. Licence-file ambiguity is a packaging trap to check before bundling anything.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/rkitover/vimpager
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `vimpager`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/dev/licence via packagers; language split and current activity partial.
