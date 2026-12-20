# ranger preview / scope.sh

## What it is

- **Category / scope:** embedded-preview / main (Tier 1)
- **Languages:** Python host (ranger); preview itself is a user shell script
- **Principal developer:** Roman Zampski (ranger project)
- **Licence:** GPL-3.0-or-later (ranger) — preview scripts are the user’s own
- **Platform:** Linux/Unix terminal
- **Status:** mature per survey
- **Repo:** see CSV row `ranger preview / scope.sh`

## Ideas worth taking

- adopt (contract shape) — The preview dispatch contract: script receives file, width, height; exit codes distinguish cacheable-success, redraw-needed, and fallbacks. This is the strongest embedded-preview contract in the survey and the shape a `tam-view`/file-manager preview dispatch should take: typed inputs, sized output, cache/redraw semantics in exit codes.
- consider — User-editable dispatch table (mime → handler chain) with plain-text fallback: the lesspipe.md idea at the file-manager layer. A Lua 5.5/5.4 dispatch table is the Tamlinux form (yazi-preview.md), composing with tam-glot converters under a hostile-file policy.
- consider — Failure is a designed outcome: handler missing/failed falls back to plain text visibly, never a blank pane.

## Things to avoid

- Do not adopt ranger/Python as the host; take the contract.
- GPL-3.0 host code is idea-only here. User preview scripts invoking external converters on hostile files need the explicit converter allow-list and sandboxing discussion in the synthesis.

## Where to look

- Survey record: CSV row `ranger preview / scope.sh`; research report embedded-preview section (“the strongest preview contract”).
- Companions: yazi-preview.md (Lua 5.4 form), lf-previewer.md, mcview.md, lesspipe.md, vifm-view.md.

## Verification

Starter notes from the survey’s primary pass (2026-12-19), consistent with the research report; source not re-inspected in this pass — check before acting.
