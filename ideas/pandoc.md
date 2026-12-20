# pandoc

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Haskell (embeds Lua 5.4 via hslua for filters)
- **Principal developer:** John MacFarlane
- **Licence:** GPL-2.0-or-later (pandoc-types and templates partly BSD-3-Clause)
- **Platform:** Linux, macOS, Windows
- **Status:** Very active; 3.14/3.15 in late 2026
- **Repo:** https://github.com/jgm/pandoc

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Universal markup converter built on a typed document AST: dozens of readers/writers (Markdown flavours, Org, reStructuredText, HTML, man/ms, LaTeX, docx, EPUB...), templates, citations, and Lua filters/custom writers that transform the AST between parse and render.

**For tam-view:** Adjacent converter and the AST/filter architecture tam-view should learn from, but a large Haskell binary is the opposite of old-hardware minimalism — bless it as an optional external converter, do not embed. Lua trap: its built-in interpreter is Lua 5.4, so filters must be written 5.4-compatible (which matches Fred's write-5.5-in-5.4-style rule) and must not assume 5.5 features; do not let a second Lua dialect creep into Tamlinux scripting.

## Things to avoid

- Licence: GPL-2.0-or-later (pandoc-types and templates partly BSD-3-Clause) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/jgm/pandoc
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `pandoc`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, Haskell, GPL-2.0-or-later, developer and embedded Lua 5.4 verified from project README/COPYRIGHT and official Lua-filters documentation in search results.
