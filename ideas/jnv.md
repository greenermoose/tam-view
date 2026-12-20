# jnv

## What it is

- **Category / scope:** structured-viewer / main (Tier 2 in this report series)
- **Languages:** Rust
- **Principal developer:** ynqa (jnv authors)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows; Homebrew/Nix/Cargo, depends on jq at runtime in some packages
- **Status:** Active, pre-1.0; v0.7.1 (2026-04-01), code Sep 2026
- **Repo:** https://github.com/ynqa/jnv

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Interactive JSON viewer plus jq filter editor with live preview, autocomplete and syntax highlighting.
- consider — write result to stdout on exit so viewer feeds pipeline.

**For tam-view:** tam-view: filter-editor-above-preview layout and exit-to-stdout contract are borrowable; jq syntax is not Lua — if tam-view queries, decide jq-compat vs Lua 5.5/5.4 explicitly.

tam-view renders Markdown/HTML/Mermaid (P2) but has no structured-data tree mode. Folding, path context, and query-with-preview are the gap.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/ynqa/jnv
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `jnv`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified via GitHub repo, Homebrew/lib.rs metadata.
