# heh

## What it is

- **Category / scope:** hex-viewer / main (Tier 1)
- **Languages:** Rust (ratatui/crossterm; also usable as a Ratatui widget)
- **Principal developer:** ndd7xv
- **Licence:** MIT
- **Platform:** Linux, macOS, Windows terminal (Arch Extra)
- **Status:** alpha per README (“not ready for production”, no backups if killed/crashing; 0.6.3 Jan 2026 per survey)
- **Repo:** https://github.com/ndd7xv/heh

## Ideas worth taking

- consider — Data-type label/inspector panels beside the hex: interpret bytes at the cursor as integers/floats/strings. The panel idea (cf. imhex.md Pattern Language) fits a read-only inspector in `tam-view`; editing does not.
- consider — Nibble-level cursor with click-to-focus hex vs ASCII panes and click-a-label-to-copy: inspection affordances, also a widget-embedding proof (heh as a ratatui widget) for the library-first lesson (minus.md).
- adopt (warning label) — Its own README warning, taken as design policy: an alpha hex *editor* with no crash backups. Any `tam-view` hex surface is read-only unless an explicit edit mode with backups exists — Fred’s open question 9.

## Things to avoid

- Reject editing-by-default and backup-less mutation outright.
- Alpha status: do not depend on it; reference only.
- Endianness/stream-length toggles (`Alt+=`, `Ctrl+e`) are editor controls; in a viewer they become inspector display options, visibly labelled.

## Where to look

- Repo README (inspected 2026-12-20): https://raw.githubusercontent.com/ndd7xv/heh/main/README.md — alpha/no-backup warning, key list (search, jump-to-byte, endianness, save), widget embedding example.
- Survey record: CSV row `heh`; companions hexyl.md, hx.md, imhex.md, ghex.md.

## Verification

README inspected 2026-12-20. Unbenchmarked; alpha claims are the project’s.
