# json-tui

## What it is

- **Category / scope:** structured-viewer / main (Tier 2 in this report series)
- **Languages:** C++ (FTXUI)
- **Principal developer:** Arthur Sonzogni
- **Licence:** MIT
- **Platform:** Linux, FreeBSD, macOS, Windows; Snap/Deb/RPM/AUR/binaries
- **Status:** Maintained; v1.2.0 tag seen in search results, exact date unverified
- **Repo:** https://github.com/ArthurSonzogni/json-tui

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Small (~300 lines claimed) inline JSON tree UI: keyboard/mouse scroll and expand, output stays inline in scrollback after exit instead of alternate-screen vanishing.

**For tam-view:** tam-view: inline-not-alternate-screen and tiny C++ footprint fit old hardware and tam-last scrollback philosophy; mouse support relevant under tam-pane.

tam-view renders Markdown/HTML/Mermaid (P2) but has no structured-data tree mode. Folding, path context, and query-with-preview are the gap.

## Things to avoid

- Do not adopt the whole program or its defaults unexamined; take the named ideas above and leave the rest.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/ArthurSonzogni/json-tui
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `json-tui`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

PARTIAL: repo/licence/language from LinuxLinks, Nix packaging and README mirror; latest release date/status not verified from primary repo. Note unrelated Python json-tui on PyPI (marco-gallegos) — name collision trap.
