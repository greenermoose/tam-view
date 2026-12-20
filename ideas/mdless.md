# mdless

## What it is

- **Category / scope:** markdown-viewer / main (Tier 2 in this report series)
- **Languages:** Ruby
- **Principal developer:** Brett Terpstra
- **Licence:** MIT
- **Platform:** macOS-first; Ruby gem/Homebrew, usable on Linux terminals
- **Status:** Active; 2.1.70 in Nov 2026
- **Repo:** https://github.com/ttscoff/mdless

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Less replacement specialised for Markdown: formatted/highlighted rendering with built-in pager and pipe support, footnotes collected after paragraphs, heading/section selection, themes via config file, optional image display via imgcat/chafa and code highlighting via Pygments, Ranger preview integration.

**For tam-view:** Shows how far a single-file-format pager can go (section jumping, footnote placement, preview mode for a file manager) — all plausible tam-view features. Ruby runtime plus optional external pygmentize/chafa helpers is a dependency chain Tamlinux should avoid on old machines; keep helpers optional and visibly degraded.

tam-view already renders Markdown with links, TOC-style headings via anchors, attention line, and link history (P2/P4). Rendered/raw toggle with R exists; navigation extras are the gap.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/ttscoff/mdless
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `mdless`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Developer, Ruby, MIT, version and features verified from gemspec/project page/RubyGems in search results.
