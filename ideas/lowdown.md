# lowdown

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** C
- **Principal developer:** Kristaps Dzonsons
- **Licence:** ISC
- **Platform:** OpenBSD, NetBSD, FreeBSD, macOS, Linux (glibc/musl), Solaris, illumos
- **Status:** Active; 3.2.1
- **Repo:** https://github.com/kristapsdz/lowdown

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Dependency-free Markdown translator (fork of hoedown, heavily reworked) producing HTML5, roff ms/man/mdoc, LaTeX, gemtext, OpenDocument and ANSI/UTF-8 terminal output.
- consider — usable as liblowdown library, sandboxed/pledge-aware, fuzzed, with lowdown-diff for comparing Markdown files.
- consider — 'lowdown -tterm file.md | less -R' is the documented viewing recipe.

**For tam-view:** Adjacent converter, but arguably the best-fit Markdown engine candidate for tam-view on old hardware: small C, no dependencies, ISC, terminal output already, library form for embedding, and roff/man output bridges Markdown docs into the man system. Check CommonMark/GFM coverage (tables, footnotes, task lists) against Fred's docs before committing; no Lua inside, so tam-view's Lua 5.5/5.4 seam stays its own.

## Things to avoid

- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/kristapsdz/lowdown
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `lowdown`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Repo, C, ISC, developer, version and output formats verified from official site and README in search results.
