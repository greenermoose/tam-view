# dasel

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Tom Wright
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows binaries; Homebrew macOS/Linux
- **Status:** Very active; v3.12.1 (2026-12-11)
- **Repo:** https://github.com/TomWright/dasel

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — One selector syntax to query/modify/convert JSON, YAML, TOML, XML, CSV, INI, HCL, KDL.
- consider — CLI plus Go library, script-friendly pipelines.

**For tam-view:** tam-view: unified-selector-over-many-formats is the alternative to per-format viewers; v3 is a distinct module path/API break — version-pinning lesson; selector language is neither jq nor Lua.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/TomWright/dasel
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `dasel`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew; YAML parser pinned to go.yaml.in/yaml v4 RC per secondary analysis — partial.
