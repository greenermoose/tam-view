# glimpse

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** Go
- **Principal developer:** araaha
- **Licence:** GPL-3.0-or-later
- **Platform:** Linux, macOS; builds on FreeBSD/OpenBSD; no Windows
- **Status:** new/active 2026 (0.1–0.3, AUR `glimpse-pager`/`glimpse-pager-bin`)
- **Repo:** https://github.com/araaha/glimpse

## Ideas worth taking

- consider — Read regular files in place instead of loading them, staying responsive on huge files, endless streams, and single endless lines. With page-spaceavenue.md’s lazy indexing, this is the large-file/streaming design pair `tam-view` needs a stated budget for.
- adopt (policy lesson) — Safe escape handling: OSC 8 hyperlinks stay clickable across wrapping and horizontal scrolling, while other terminal control sequences are never passed through. `tam-view` already sanitises raw control bytes in layout (P03) and gates OSC 8 (P04); “links survive reflow, everything else is dropped” is the crisp policy statement to copy.
- consider — Vim-like `:` commands with `:set` and autocomplete, counts, `gg`/`G`. `tam-view` already has `:` file commands (`:n/:p/:x/:f`) and `Ng` jumps (P01); a visible command line with completion is the extension, TOML rebinds are not (see avoid).
- consider — Keys bound to shell commands receiving current file and line: the viewer as a scriptable surface, composable with `tam-clam` pipelines rather than a dead end.
- consider — Short-input behaviour and following-files handling as documented first-class cases (README sections), including how early quit interacts with producers.

## Things to avoid

- GPL-3.0-or-later: idea source only unless Fred accepts copyleft here. Do not copy code.
- TOML rebinds: Tamlinux scripting/config is Lua 5.5 written 5.4-compatible (Plan 68, lua-modules guide). Borrow the rebind shape, not the format.
- Young project: responsiveness is unbenchmarked. The “most recent million distinct links” cap is the kind of stated budget `tam-view` should publish per mode — after measuring its own.

## Where to look

- Repo README `master` branch (inspected 2026-12-20): https://raw.githubusercontent.com/araaha/glimpse/master/README.md — Highlights cover in-place reading, OSC 8-across-wrap, scriptable keys, and bundled completions. (`main` branch path 404s; use `master`.)
- Survey record: CSV row `glimpse`.

## Verification

README/AUR licence verified in survey and 2026-12-20. Not installed here (`glimpse` absent); nothing run-tested.
