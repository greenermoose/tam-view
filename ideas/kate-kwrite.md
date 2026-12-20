# Kate / KWrite

## What it is

- **Category / scope:** boundary-gui / boundary (Tier 3 in this report series)
- **Languages:** C++ (Qt / KDE Frameworks)
- **Principal developer:** KDE; Christoph Cullmann and contributors
- **Licence:** LGPL-2.0-or-later and MIT (per-file SPDX)
- **Platform:** GUI (Qt/Wayland); Linux, Windows, macOS
- **Status:** Active (25.08 line 2025)
- **Repo:** https://invent.kde.org/utilities/kate

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Powerful multi-document GUI editor.
- consider — KatePart reusable editor component embeddable in other KDE apps, syntax highlighting for 300+ formats, LSP client, sessions/projects. KWrite is the lighter shell on the same part.

**For tam-view:** Embeddable-component (KatePart) idea mirrors tam-view as a reusable Tamlinux text-view component; Qt/KDE stack is boundary weight for old computers.

## Things to avoid

- Licence: LGPL-2.0-or-later and MIT (per-file SPDX) — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Do not take the GUI/framework footprint as the terminal default; it is a boundary reference for the interaction idea only.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://invent.kde.org/utilities/kate
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Kate / KWrite`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language from KDE mirror README.
