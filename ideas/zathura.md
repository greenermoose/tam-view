# zathura

## What it is

- **Category / scope:** boundary-gui / boundary (Tier 3 in this report series)
- **Languages:** C (GTK, girara UI library)
- **Principal developer:** Moritz Lipp, Sebastian Ramacher and contributors (pwmt)
- **Licence:** Zlib
- **Platform:** GUI (GTK/Wayland-X11); Linux/Unix
- **Status:** Active (2026.10.23)
- **Repo:** https://github.com/pwmt/zathura

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Minimal keyboard-driven document viewer (PDF via poppler/mupdf plugins, DjVu, PostScript, comic book): vim-like keys, plugin-per-format architecture, plain-text config. A viewer, not an editor, by design.

**For tam-view:** Plugin-per-format viewer architecture and keyboard-first GUI viewing are directly relevant if tam-view grows document formats; separate-process/format-plugin isolation is a safety model. GUI/PDF scope is boundary for the text viewer.

## Things to avoid

- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/pwmt/zathura
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `zathura`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/developers via packagers and project pages.
