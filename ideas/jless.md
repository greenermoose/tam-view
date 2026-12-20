# jless

## What it is

- **Category / scope:** structured-viewer / main (Tier 1)
- **Languages:** Rust
- **Principal developer:** Paul Julius Martinez
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows (terminal)
- **Status:** active per survey (Arch packaged)
- **Repo:** https://github.com/PaulJuliusMartinez/jless

The closest structured-mode model: `less` keys over a folding JSON/YAML tree.

## Ideas worth taking

- consider — Line mode vs data mode: the same document browsable as flat lines (pager skills transfer) or as a collapsible tree (structure visible). Modes over one text object, visibly labelled, is the synthesis direction; jless states it cleanest.
- consider — Folding/collapsing nodes with vim navigation and search. `tam-view` folds nothing today; folding shared across structured/table/markdown modes is the reusable mechanism.
- consider — Visible path context (where in the tree am I) in the status/footer area. `tam-view` footer already shows `<path> | L<n> <top>-<bot>/<total>` (P04); a data path is the structured analogue.
- consider — Replacing the `less + jq + editor` three-tool dance with one viewer that keeps pager muscle memory. The adoption lesson: new modes must speak existing keys (`j/k`, `/`, `n/N`, `q`) first.

## Things to avoid

- Whole-input loading assumptions: a tree mode must state its memory budget and fall back to line mode on huge/NDJSON-streaming input (see vy.md caution, fx.md).
- Do not invent a query language where a Lua 5.5/5.4 seam is required (see fx.md JS warning, fblog.md LuaJIT warning).

## Where to look

- Repo (inspected 2026-12-20): https://github.com/PaulJuliusMartinez/jless — “command-line JSON viewer designed for reading, exploring, and searching through JSON data”.
- Survey record: CSV row `jless`; companions fx.md, vy.md.

## Verification

Features/licence verified in survey; repo re-inspected 2026-12-20. Not installed here; unbenchmarked.
