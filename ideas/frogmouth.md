# frogmouth

## What it is

- **Category / scope:** markdown-viewer / main (Tier 1)
- **Languages:** Python (Textual framework); requires Python ≥3.8 (README says 3.8+, survey noted higher in practice)
- **Principal developer:** Textualize
- **Licence:** MIT (per survey)
- **Platform:** Linux, macOS, Windows
- **Status:** apparently unmaintained per survey; README still current-facing
- **Repo:** https://github.com/Textualize/frogmouth

“Markdown as a browser, not a pager”: the navigation reference, not a runtime model.

## Ideas worth taking

- consider — Automatic table-of-contents sidebar generated from headings. `tam-view` has heading anchors and link following (P04) but no TOC pane; a TOC jump-list is the cheapest large-document navigation win.
- consider — Browser-like back/forward history stack and bookmarks across documents. `tam-view` holds a link-history stack within/between local files (P04); bookmarks and a visible history list are the extension.
- consider — Local-file pane plus address bar as one surface: opening by path, browsing a directory, and following links without leaving the viewer. Maps to a document-set browser (glow.md TUI discovery).
- consider — Mouse-or-keyboard parity stated up front (Tab/Shift-Tab between controls): every mouse action needs a keyboard path, which `tam-view` already enforces by design (P04 guide `g`).

## Things to avoid

- Reject the Python/Textual runtime as a `tam-view` default: no Python in Tamlinux repositories (Plan 68), startup/RAM cost on old hardware. Borrow navigation, reimplement natively.
- Apparently unmaintained: do not depend on upstream fixes; treat as a design reference only.
- Browser chrome must not eat the text: TOC/bookmarks/history are toggleable panes over the same rendered document (P02 raw/rendered model), with the text always one key away.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/Textualize/frogmouth/main/README.md — “familiar browser-like navigation stack, history, bookmarks, and table of contents”, `gh` GitHub README loading, F1 help.
- Survey record: CSV row `frogmouth`; companions glow.md, info.md.

## Verification

README inspected 2026-12-20 (Python requirement, navigation features). Maintenance status rests on the survey’s secondary pass — partial.
