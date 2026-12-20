# Taplo

## What it is

- **Category / scope:** structured-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Rust
- **Principal developer:** tamasfe (handle only verified)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows; Arch Extra taplo-cli
- **Status:** Maintained; v0.10.0 current in Arch/Homebrew Dec 2026
- **Repo:** https://github.com/tamasfe/taplo

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — TOML 1.0 toolkit: formatter, syntactic and JSON-schema validation, embeddable language server.
- consider — schema-aware viewing of config files.

**For tam-view:** tam-view: TOML is likely Tamlinux config territory — schema validation + formatting lessons; LSP scope is beyond a viewer, borrow parser/validator ideas only; Rust binary OK on old hardware.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/tamasfe/taplo
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Taplo`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo/Arch/Homebrew; developer real name not verified; README self-describes project as young with correctness not guaranteed.
