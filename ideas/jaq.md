# jaq

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** Michael Färber (01mf02)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows; musl binaries, Cargo
- **Status:** Active; v3.2.0 in Homebrew Dec 2026
- **Repo:** https://github.com/01mf02/jaq

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — jq clone focused on correctness/speed/simplicity (project claims, unbenchmarked here).
- consider — drop-in CLI plus jaq-core library for embedding jq programs, extra YAML/CBOR/TOML/XML formats, audited/fuzzed per README.

**For tam-view:** tam-view: if tam-view embeds a jq engine, jaq-core/vy precedent shows library-first design; Rust dependency vs C jq footprint on old hardware; still not Lua.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/01mf02/jaq
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `jaq`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Homebrew; speed claims are project's, unbenchmarked.
