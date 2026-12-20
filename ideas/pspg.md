# pspg

## What it is

- **Category / scope:** tabular-viewer / main (Tier 1)
- **Languages:** C (ncurses)
- **Principal developer:** Pavel Stehule (okbob)
- **Licence:** BSD-2-Clause
- **Platform:** Linux, macOS, Windows under WSL2 (no native Windows install)
- **Status:** maintained per survey (packaged widely)
- **Repo:** https://github.com/okbob/pspg

The pager-heritage table viewer: born as a `psql` pager, now any tabular output.

## Ideas worth taking

- consider — Freeze first rows/columns, sort by numeric column, mouse support, and copy-a-selected-range to clipboard, in a small C/ncurses footprint. This is the old-hardware existence proof for a table mode (contrast visidata.md Python, rich-cli.md).
- consider — Themes as named looks (`mcview`, FoxPro, blackwhite) with CLI-over-config precedence (`PSQL_PAGER='pspg -X -b'`, `~/.pspgconf`): pager honouring its host tool’s environment contract (page-spaceavenue.md’s precedence lesson, older form).
- consider — `-F/--quit-if-one-screen`, `-X` preserve-content-after-exit (the `more` persona lesson: leaving viewed text in place is configurable, visibly), progressive load toggle, file-watch toggle, and `--only-for-tables` (fall back to a plain pager for non-tabular output). Mode honesty: know when you are not a table.
- consider — Format deduction from suffix with `--ignore_file_suffix`, and query-stream stdin handling: dispatch by shape, with an override.

## Things to avoid

- SQL-client integrations (`psql`/`mysql`/`sqlite`/`pgcli`…) are the host context, not `tam-view` scope; take the table pager contract, not DB tooling.
- Theme/look options must not override the plain-text, screen-reader and `TERM=linux` fallbacks `tam-view` guarantees (P03/P04).
- BSD-2-Clause is permissive, but any code reuse still goes through UPSTREAM.md/COPYRIGHT recording.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/okbob/pspg/master/README.md — “Main target” list (freeze, sort, themes, mouse, clipboard range) and full option list (`-F`, `-X`, `--only-for-tables`, `--no-progressive-load`, …).
- Survey record: CSV row `pspg`; companions csvlens.md, mcview.md.

## Verification

README inspected 2026-12-20; BSD-2-Clause per survey. Not installed here; unbenchmarked.
