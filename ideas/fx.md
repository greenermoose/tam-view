# fx

## What it is

- **Category / scope:** structured-viewer / main (Tier 1)
- **Languages:** Go (embedded goja JavaScript engine; npm build is a reduced-JS variant — trap)
- **Principal developer:** Anton Medvedev
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows; single Go binary
- **Status:** very active (v40.0.2, 2026-11-20 per survey)
- **Repo:** https://github.com/antonmedv/fx

## Ideas worth taking

- consider — Browse first, then query: collapsible tree + search for reading, with live in-viewer query (v40) and key completion layered on only when wanted. The sequencing is the lesson: exploration must never require writing a query first.
- consider — Live preview of query results as you type, beside the tree. vy.md does the side-by-side form; either way, query-with-preview beats query-then-dump for a viewer.
- consider — One binary reading beyond JSON (YAML/TOML, and newer XML/HTML/EDN per project docs): format breadth behind one tree UI, with plain fallback where parsing fails.

## Things to avoid

- Reject the JavaScript expression language for `tam-view`: Tamlinux scripts in Lua 5.5 written 5.4-compatible (Plan 68). Borrow the live-query UX, implement the seam in PUC Lua 5.5/5.4, sandboxed with instruction/time limits.
- Do not ship the npm reduced build’s limitations by accident; the Go binary is the reference.
- Whole-input loading: state the budget and degrade to line mode (jless.md).

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/antonmedv/fx/master/README.md — points to full docs at fx.wtf; MIT licence stated in README.
- Survey record: CSV row `fx`; companions jless.md, vy.md, fblog.md (Lua-seam cousin).

## Verification

Repo/licence/language and v40 live-query verified in survey from project docs; README re-inspected 2026-12-20 (full feature docs live off-README, so detailed claims rest on the survey’s primary-source pass). Unbenchmarked.
