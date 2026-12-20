# Emacs view-mode (view-file / view-buffer)

## What it is

- **Category / scope:** editor-viewer / main (Tier 1)
- **Languages:** Emacs Lisp (inside Emacs)
- **Principal developer:** Emacs project (FSF)
- **Licence:** GPL-3.0-or-later (Emacs)
- **Platform:** Linux, macOS, Windows (wherever Emacs runs)
- **Status:** active, core Emacs feature
- **Repo:** see CSV row `Emacs view-mode (view-file / view-buffer)`

## Ideas worth taking

- adopt (semantics) — Viewing as a transient state of an existing surface, with return-to-where-you-were semantics: enter view, move/read/search, exit back to exactly the prior position and context. The cleanest statement in the survey of what `tam-view` already does at process level (leave last page visible, prompt below it — P1) and what any future mode (hex/table/diff) must preserve on exit.
- consider — Read-only-by-default with explicit, visible transition to edit: the mode boundary is labelled in the modeline. `tam-view` analogue: hex/table/diff modes are read-only; editing is Fred’s open question 9, and if ever allowed it is a labelled mode change, never a silent one (heh.md).

## Things to avoid

- Do not adopt Emacs as the viewer engine (footprint, Lisp host); take the state semantics only.
- GPL host: idea source only.

## Where to look

- Survey record: CSV row `Emacs view-mode (view-file / view-buffer)`; research report editor-as-viewer section (“cleanest statement of viewing as a transient state”).
- Companions: vim-view.md, nano-view.md, nvimpager.md, vimpager.md (wrapper layer), neovim-viewer.md.

## Verification

Starter notes from the survey’s primary pass, consistent with the research report; Emacs itself not inspected in this pass — check `view-mode` docs before acting.
