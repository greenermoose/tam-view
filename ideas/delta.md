# delta (git-delta)

## What it is

- **Category / scope:** diff-viewer / main (Tier 1)
- **Languages:** Rust
- **Principal developer:** Dan Davison
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows (package name `git-delta`, executable `delta`)
- **Status:** active per survey; README now also describes an experimental TUI mode
- **Repo:** https://github.com/dandavison/delta

## Ideas worth taking

- consider — Pager-filter architecture: stdin diff in, styled ANSI out, with the real pager underneath. The seam lesson for `tam-view`: a diff *mode* can render into the existing pager (P01/P03 sidecar spans) instead of replacing it — but a first-class mode with file navigation (diffnav.md) is the stronger shape.
- consider — Word-level (intra-line) diff highlighting, side-by-side option, hyperlinks to source, hunk navigation (`n`/`N` between diff sections via `navigate=true`). Section-jump keys are the diff analogue of lnav.md’s error index: glancing structure, visibly counted.
- consider — Dark/light auto-detection and theme override (`T`): adaptive styling with a visible override, same policy as glow.md `-s auto`.

## Things to avoid

- The experimental TUI (gitu-based, “make breaking changes”) is not a stable model; do not build on it.
- Git-specific config (`core.pager`, `interactive.diffFilter`, merge `zdiff3`) is host integration, not viewer scope; `tam-view`diff mode should accept plain unified diffs first.
- Name collision: package `git-delta` vs executable `delta` vs other “delta” binaries — disambiguate in any packaging note.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/dandavison/delta/master/README.md — git config contract, `navigate`, dark/light, and the experimental-TUI warning.
- Survey record: CSV row `delta (git-delta)`; companions diffnav.md, difftastic.md, riff.md.

## Verification

README inspected 2026-12-20. Not installed here; unbenchmarked.
