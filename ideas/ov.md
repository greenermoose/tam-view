# ov

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** Go
- **Principal developer:** Noboru Saito (noborus)
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows, FreeBSD
- **Status:** active (0.55.0, 2026 per survey)
- **Repo:** https://github.com/noborus/ov

## Ideas worth taking

- consider — Fixed header lines and header columns: freeze the first N lines/columns while scrolling logs and tables. `tam-view` has neither; this is core to a log/table mode.
- consider — Column mode for tabular text, including column rainbow colouring. Related to csvlens.md/pspg.md; `tam-view` renders markup tables (P2) but has no column mode over raw text.
- consider — Follow / watch / exec modes as first-class, visibly labelled states. `tam-view` holds watch-by-default plus `F` follow (P5); watch-an-exec'ing-command is the extension.
- consider — Opening files larger than memory, and compressed files. `tam-view` spools/streams pipes; a stated per-mode memory budget (index lazily, degrade visibly) is the lesson, not the claim itself.
- consider — Incremental/regex/filter search and multi-colour highlights (multiple simultaneous search patterns, each its own colour). `tam-view` has single-pattern search highlighting (P03); multi-pattern colour is cheap once sidecar spans exist.
- consider — Deliberately no syntax highlighting, trading it for the modes above. The complementarity is the design lesson: `tam-view` should add highlighting (moor.md) without losing header/column/follow modes (ov.md).

## Things to avoid

- Reject “no highlighting ever” as a `tam-view` rule; reject also highlighting-by-default with no size/line-length cutoff on huge files.
- Do not ship the larger-than-memory claim unmeasured: it is the project's, unbenchmarked here.
- Companion client/server form is separate (ovcs.md); do not let a persistent server become the only invocation shape.

## Where to look

- Repo README (inspected 2026-12-20): https://github.com/noborus/ov — table of contents confirms column mode, header column, and column rainbow mode sections.
- Survey record: CSV row `ov`; research report’s “closest comparators” section.

## Verification

Features and MIT licence verified in the 2026-12-19 survey; README structure re-inspected 2026-12-20. Large-file and speed claims unbenchmarked.
