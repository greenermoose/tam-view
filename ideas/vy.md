# vy

## What it is

- **Category / scope:** structured-viewer / main (Tier 1)
- **Languages:** Rust (jaq query engine)
- **Principal developer:** ynqa (handle only — partial)
- **Licence:** see repo (survey row; verify at pinned version before reuse)
- **Platform:** Linux/macOS/Windows terminal (per docs site)
- **Status:** new/active 2026; successor idea to `jnv`
- **Repo:** https://github.com/ynqa/vy

## Ideas worth taking

- consider — Subtree focus/exploration: navigate to a subtree and treat it as the document, with goto. Complements jless.md folding: focus is folding with a changed root, and the footer/path must show it visibly.
- consider — Side-by-side query results (jaq input beside output) for JSON and YAML, with NDJSON treated as separate documents rather than one array. The NDJSON stance matters for log mode: lines are documents, not a broken array.
- consider — One tree UI for JSON+YAML with query attached, instead of a converter step (`yq`/`dasel` chains) before viewing.

## Things to avoid

- It reads whole input first (survey caution): on huge files that fails the old-hardware test. Any `tam-view` borrowing must state a budget and fall back to line streaming.
- jaq as the query seam conflicts with the Lua 5.5/5.4 rule in spirit (fx.md); borrow focus/preview UX, not the engine, unless Fred decides otherwise.
- Principal/licence depth is partial in the survey; verify before dependence.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/ynqa/vy/main/README.md — “Explore and query JSON and YAML, right in your terminal”, demos of goto, subtree focus, and side-by-side jaq results; docs at vy.ynqa.dev.
- Survey record: CSV row `vy`; companions jless.md, fx.md, jnv.md.

## Verification

README inspected 2026-12-20; developer/licence/platform depth partial per survey. Unbenchmarked.
