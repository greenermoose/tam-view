# journalctl (systemd)

## What it is

- **Category / scope:** log-viewer / main (Tier 1)
- **Languages:** C
- **Principal developer:** systemd project
- **Licence:** LGPL-2.1-or-later (journalctl sources; systemd tree is mixed — partial per survey)
- **Platform:** Linux (systemd systems, including Arch/Tamlinux)
- **Status:** active, core system component
- **Repo:** https://github.com/systemd/systemd

## Ideas worth taking

- consider — Consume structured journal fields rather than scraping text: `--output=json`, unit/priority/boot/time filters, and catalog explanations. For `tam-view` on Tamlinux this is the main log source; a log mode should render `PRIORITY` and `_SYSTEMD_UNIT` visibly (severity + unit), as lnav.md does with journalctl JSON.
- consider — Output formats as a first-class choice (short, verbose, JSON, export): the same underlying journal, several faithful renderings. Mirrors `tam-view` raw/rendered toggle `R` (P2).
- adopt (interop rule) — Pager integration honesty: respect when output is a TTY vs piped, and never consume/block a pipeline unexpectedly. `tam-view` redirected output already stays byte-for-byte unless `-R` is passed.

## Things to avoid

- Do not hard-depend on systemd internals beyond the documented `journalctl` CLI/JSON surface; degrade gracefully (plain text follow) where the journal is unavailable.
- Do not present unit/priority filtering as hiding data: show active filters and counts visibly.
- Whole-tree licence is mixed; journalctl-source licence verified in survey, other components partial.

## Where to look

- Installed `journalctl(1)` on this host; repo above.
- Survey record: CSV row `journalctl (systemd)`; companions lnav.md, tail-f.md.

## Verification

Repo and journalctl SPDX verified in the 2026-12-19 survey. Not run as a viewer here; no systemd-internal behaviour assumed beyond the CLI.
