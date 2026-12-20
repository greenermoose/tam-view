# difftastic (difft)

## What it is

- **Category / scope:** diff-viewer / main (Tier 1)
- **Languages:** Rust (vendored tree-sitter parsers in C)
- **Principal developer:** Wilfred Hughes
- **Licence:** MIT (per survey; verify at pinned version)
- **Platform:** Linux, macOS, Windows terminal
- **Status:** active per survey
- **Repo:** https://github.com/Wilfred/difftastic

## Ideas worth taking

- consider — Structural diff: compare syntax trees, not lines, so a reformat shows only real changes and whitespace significance is understood. Human-only output (“does not generate patches”) is an honest scope statement `tam-view` should copy for any diff mode.
- consider — Conservative fallback: parse errors fall back to line-oriented diff “to ensure difftastic never claims two syntactically different files are the same”. The principle generalises: every richer mode needs a plainer fallback that never silently claims equivalence.
- reject (as default) — Tree-sitter parser-bundle cost on old hardware (README: “scales relatively poorly on files with a large number of changes, and can use a lot of memory”; “regularly has releases that fix crashes”). Idea reference, optional backend at most.

## Things to avoid

- Do not make structural diff the only diff: no patches, no merging — state non-goals as plainly as its README does.
- Side-by-side display “can be confusing” (README) — if offered, needs the keyboard-complete, visibly labelled treatment of delta.md.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/Wilfred/difftastic/master/README.md — structural examples, git integration, Known Issues (performance/display/robustness) and Non-goals (patching/merging) sections.
- Survey record: CSV row `difftastic (difft)`; companions delta.md, diffnav.md, riff.md.

## Verification

README inspected 2026-12-20. Unbenchmarked here; performance caveats are the project’s own.
