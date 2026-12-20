# diffnav

## What it is

- **Category / scope:** diff-viewer / main (Tier 1)
- **Languages:** Go
- **Principal developer:** Dolev Hadar (dlvhdr)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows terminal
- **Status:** active (0.14.0 Dec 2026 per survey)
- **Repo:** https://github.com/dlvhdr/diffnav

## Ideas worth taking

- consider — GitHub-like file-tree navigation pane beside a delta-rendered diff viewport: many-file navigation as a first-class pane, not a scroll-through. Directly relevant to `tam-view` multi-file lists (`:n/:p`, P01) and to frogmouth.md’s TOC pane pattern: tree/list pane + document pane, keyboard-switchable, visibly focussed.
- consider — Rendering delegated to an established diff stylist (delta) while diffnav owns navigation: separation of navigation chrome from rendering engine. `tam-view` analogue: P01 pager owns navigation; libtam-render owns rendering (P04).

## Things to avoid

- GitHub-shaped chrome must not become the only layout; single-file diffs need the plain pager surface.
- Do not hard-depend on delta the binary; the lesson is the pane split, rendering stays in-process (sidecar spans, P03).

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/dlvhdr/diffnav/main/README.md — “A git diff pager based on delta but with a file tree, à la GitHub.”
- Survey record: CSV row `diffnav`; companions delta.md, difftastic.md, frogmouth.md.

## Verification

README inspected 2026-12-20. Unbenchmarked.
