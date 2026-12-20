# lnav

## What it is

- **Category / scope:** log-viewer / main (Tier 1)
- **Languages:** C++ (C++14; Rust for the PRQL compiler per README)
- **Principal developer:** tstack
- **Licence:** BSD-2-Clause
- **Platform:** Linux, macOS, FreeBSD, Windows (static binaries)
- **Status:** active (v0.14.1 in survey, pushed 2026-12)
- **Repo:** https://github.com/tstack/lnav

The reference richer log viewer: the feature set a `tam-view` log mode should be judged against, if not matched wholesale.

## Ideas worth taking

- consider — Automatic log-format detection, so plain text, syslog, and JSON-lines all get structure without per-file configuration. `tam-view` has no format detection; this is the log mode’s entry fee.
- consider — Merging many files (and decompressed files) into one timeline ordered by timestamp. Multi-source follow needs a layout decision: merged timeline (lnav, kubetail.md) vs pane-per-source (multitail.md). Fred’s open question 3.
- consider — Following across renames and discovering new files in a directory. `tam-view` watch already recovers atomic saves and file replacement (P05); directory-level discovery (new rotated file appears) is the extension.
- consider — Error/warning index with jump keys and visible counts. Fits Fred’s visible-state preference exactly: severity should be glanceable, and filtered/dropped lines must never vanish silently (angle-grinder.md’s negative lesson).
- consider — Pretty-printed JSON-lines, regex search/highlight/filter, and a histogram over time. The histogram is the glanceable panel Gonzo.md also reaches for.
- consider — Query over messages (SQLite, and PRQL) including `journalctl` JSON fields (`PRIORITY`, `_SYSTEMD_UNIT`). For Tamlinux, consuming structured journal output beats scraping text (journalctl.md).
- reject (as default) — The full SQLite/PCRE2/libarchive footprint as the always-on viewer on old hardware. Take detection, merging, and the error index; make query an explicit, budgeted mode.

## Things to avoid

- Do not let format auto-detection become invisible magic: show the detected format and allow override visibly.
- Previous/next error navigation must not hide context lines; filtered views need counts.
- Performance and format-coverage claims are the project’s, unbenchmarked here.

## Where to look

- Repo (inspected 2026-12-20): https://github.com/tstack/lnav
- Survey record: CSV row `lnav`; companions journalctl.md, tail-f.md, hl.md, fblog.md, multitail.md, gonzo.md.

## Verification

Repo, BSD-2-Clause licence, language, and features verified in the 2026-12-19 survey; repo re-inspected 2026-12-20. `lnav` is not installed here; nothing run-tested.
