# yazi preview

## What it is

- **Category / scope:** embedded-preview / main (Tier 1)
- **Languages:** Rust host; preview plugins in Lua 5.4
- **Principal developer:** Sxyazi and contributors (handle-level per survey)
- **Licence:** MIT (per survey; verify at pinned version)
- **Platform:** Linux, macOS, Windows terminal
- **Status:** active; installed here as `yazi 26.9.1 (Arch Linux 2026-09-04)`, verified locally 2026-12-20
- **Repo:** see CSV row `yazi preview`

## Ideas worth taking

- consider — Lua preview plugins: user-extensible preview dispatch written in Lua 5.4, the closest compatible scripting reference for a `tam-view` preview/format seam (PUC Lua 5.5/5.4 rule; contrast nvimpager.md/page-i60r.md LuaJIT 5.1 and fblog.md mlua).
- consider — Async preview with preloading: the next item’s preview starts before focus arrives, so navigation never waits on rendering. A `tam-view` file-list (`:n/:p`) analogue worth stating as a budget, not a claim.
- consider — Preview as a separate, replaceable component per mime type (links ranger-scope-sh.md contract form in Lua).

## Things to avoid

- Plugin Lua still needs sandboxing (instruction/time limits, no ambient shell) before running on hostile files; yazi-host trust does not transfer automatically.
- Do not adopt the Rust file-manager host; take the plugin/dispatch shape.

## Where to look

- Installed `yazi --version` (26.9.1) on this host.
- Survey record: CSV row `yazi preview`; companions ranger-scope-sh.md, lf-previewer.md, mcview.md, fblog.md (Lua-filter UX cousin).

## Verification

Local version verified 2026-12-20; plugin-language claims from the survey’s primary pass. Preview internals not re-inspected in this pass — check docs before acting.
