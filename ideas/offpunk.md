# offpunk

## What it is

- **Category / scope:** document-adjacent / adjacent (Tier 3 in this report series)
- **Languages:** Python
- **Principal developer:** Ploum (Lionel Dricot)
- **Licence:** AGPL-3.0-or-later (earlier releases BSD-2-Clause)
- **Platform:** Linux and other Python platforms (terminal)
- **Status:** Active; 3.2 development line in 2026, packaged in Fedora/Debian/AUR
- **Repo:** https://git.sr.ht/~lioploum/offpunk

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Offline-first command-line browser/feed reader for Web, Gemini, Gopher, Spartan and RSS/Atom: permanent cache, sync-then-disconnect workflow, tours/queues of pages to read later, renders HTML/gemtext/gophermap/text/feeds and even pictures in the terminal.
- consider — fork of AV-98.

**For tam-view:** Adjacent, but its offline-first cache/tour model fits Tamlinux's old-laptop, intermittent-connectivity reality: tam-view reading lists and cached docs should work fully disconnected. Python dependency stack (requests, readability, feedparser...) is heavy; AGPL is a further reason to borrow the model only. Licence changed over time — check version before any reuse.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Licence: AGPL-3.0-or-later (earlier releases BSD-2-Clause) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://git.sr.ht/~lioploum/offpunk
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `offpunk`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Partial verification: developer/Python/protocols/offline model from README and distro packaging; AGPL-3.0-or-later from current packaging vs BSD-2-Clause in older sources, change point not pinned.
