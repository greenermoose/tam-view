# vis

## What it is

- **Category / scope:** editor-viewer / boundary (Tier 3 in this report series)
- **Languages:** C; Lua (>=5.2, LPeg lexers)
- **Principal developer:** Marc André Tanner (martanne)
- **Licence:** ISC (with MIT/CC0/ISC-like parts)
- **Platform:** Terminal; Linux/Unix
- **Status:** Active but slow releases (0.9, 2024)
- **Repo:** https://github.com/martanne/vis

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Vi-like modal editor combining Vim with Plan 9 sam structural regular expressions, multiple selections, LPeg/Lua syntax highlighting, small legacy-free C core for resource-constrained environments, Lua in-process extension API.

**For tam-view:** Structural-regex and small-C-core + Lua design is highly relevant to a richer tam-view (view by structure, not just lines). Lua version: upstream requires >=5.2, distro builds seen for 5.2-5.4; Lua 5.5 support unverified — test before citing as 5.5-compatible.

tam-view is a viewer, not an editor engine. The wrapper layer (strip chrome, no swap, q to quit, return-to-position) is the lesson, not the editor.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/martanne/vis
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `vis`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo/licence/Lua requirement verified; 5.5 compatibility partial/unverified.
