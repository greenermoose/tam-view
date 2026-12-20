# mcview (Midnight Commander internal viewer)

## What it is

- **Category / scope:** embedded-preview / main (Tier 1)
- **Languages:** C (Midnight Commander)
- **Principal developer:** Midnight Commander project (survey row)
- **Licence:** see survey row / MC project (verify at pinned version — partial)
- **Platform:** Linux/Unix terminal
- **Status:** active as part of Midnight Commander per survey
- **Repo:** see CSV row `mcview (Midnight Commander internal viewer)`

## Ideas worth taking

- consider — argv0 multi-call binary with hex/text toggle and magic-based external filters: one binary, several personas, format dispatch by content magic invoking external converters. The multi-call shape is also pspg.md’s `--only-for-tables` honesty and more.md’s persona lesson, with a visible mode line added.
- consider — Hex/text as two views of one object (with heh.md inspector panels as the richer hex view): mode-over-one-object again, hex included.

## Things to avoid

- Midnight Commander as a whole is a file-manager dependency; take the viewer/dispatch contract, not the host application.
- External filters invoked on hostile files need the same security review as lesspipe.md/tam-glot converters: explicit converter list, fail-soft to plain text, no shell interpolation of filenames.
- Licence/repo depth is partial in the survey; verify before any reuse.

## Where to look

- Survey record: CSV row `mcview (Midnight Commander internal viewer)` and the embedded-preview section of the research report.
- Companions: ranger-scope-sh.md (strongest dispatch contract), yazi-preview.md, lf-previewer.md, vifm-view.md, pspg.md.

## Verification

Starter notes from the survey’s primary pass (2026-12-19); not re-inspected at source in this pass — check source before acting (README-ideas rule).
