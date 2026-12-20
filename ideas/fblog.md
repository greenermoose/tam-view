# fblog

## What it is

- **Category / scope:** log-viewer / main (Tier 2 in this report series)
- **Languages:** Rust; Lua filter via mlua
- **Principal developer:** Patrick Haun (brocode)
- **Licence:** WTFPL (project); bundled crates include MIT/Apache-2.0/MPL-2.0 etc. per Gentoo
- **Platform:** Linux/macOS/BSD
- **Status:** Active; 4.17.0 in package results
- **Repo:** https://github.com/brocode/fblog

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — JSON log viewer: auto-detect message/severity/timestamp, template formatting (Handlebars helpers), Lua filter expressions with fields sanitised to Lua identifiers/nested tables, --print-lua to show generated code, config TOML.

**For tam-view:** tam-view Lua seam reference: small filter expressions over structured fields fits Fred's Lua direction, BUT mlua build pulls luajit-src and lua-src 5.4.8 crates — LuaJIT (5.1) conflicts with Lua 5.5-written-5.4-compatible rule; tam-view must use PUC Lua 5.5/5.4, not copy this binding choice

tam-view watches named files by default and has F follow (P5), but has no log-format detection, merged multi-file timeline, or error index. That gap is this category's main lesson.

## Things to avoid

- Lua flavour conflict: this project's Lua is not PUC Lua 5.5/5.4-compatible. Borrow UX, not the binding.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/brocode/fblog
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `fblog`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/developer/licence/language and Lua filter; which Lua flavour is default at runtime unverified — partial, flag LuaJIT conflict
