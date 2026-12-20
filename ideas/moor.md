# moor (formerly moar)

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** Go
- **Principal developer:** Johan Walles (walles)
- **Licence:** BSD-2-Clause / BSD-2-Clause-Views (packaging variance; check the LICENSE file — GitHub licence detection shows NOASSERTION, a trap)
- **Platform:** Linux, macOS, Windows, BSD
- **Status:** active (2.19.x in Arch/Homebrew, 2026 per survey); renamed `moar` → `moor` at 2.0.0
- **Repo:** https://github.com/walles/moor

## Ideas worth taking

- consider — Zero-config defaults that “just do the right thing” with no configuration: the closest modern model for `tam-view`'s richer-viewer defaults. First-run experience is the feature; configuration is the fallback, not the prerequisite.
- consider — Syntax highlighting by default (via Chroma), with an escape hatch to plain. `tam-view` highlights rendered markup and search hits today (P03 sidecar spans) but has no general source highlighting; see the budget warning below.
- consider — Incremental `&` filtering while reading, background reading, and multithreaded search. `tam-view` reads/watches in background already; incremental filter with a visible count is the gap.
- consider — ANSI aesthetic handling including hyperlinks, so piped colour survives paging. Partly held (P03/P04 OSC 8 policy, sanitised raw bytes); hyperlink-across-wrap preservation is the check.
- consider — Embedding API: a pager other programs can embed, not only execute. Relevant if `tam-view` modes should live inside `tam-last` scrollback or a file manager (see minus.md).

## Things to avoid

- Do not adopt the Go/Chroma footprint as evidence it is cheap on old hardware; binary size, grammar set, and startup must be budgeted and measured on Fred's slowest machine.
- Do not copy the licence detection shortcut: verify BSD-2-Clause vs BSD-2-Clause-Views at the pinned version before any reuse.
- Zero-config must not become invisible-config: mode, filter, and highlight-skipped state need a visible line (Fred's visible-state preference).

## Where to look

- Repo README (inspected 2026-12-20): https://github.com/walles/moor — “designed to just do the right thing without any configuration”, “reads and displays UTF-8 encoded text from files or pipes”, noted overlap with `bat` preprocessing (highlighting, JSON formatting).
- Survey record: CSV row `moor (formerly moar)`; chroma.md for the highlighting engine underneath.

## Verification

Repo, rename, and features verified at primary sources in the 2026-12-19 survey and re-inspected 2026-12-20. Performance (“snappy”) is a project claim, unbenchmarked here.
