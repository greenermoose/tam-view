# Visual Studio Code

## What it is

- **Category / scope:** boundary-gui / boundary (Tier 3 in this report series)
- **Languages:** TypeScript/JavaScript; C++ (Electron shell)
- **Principal developer:** Microsoft
- **Licence:** MIT for Code-OSS source; Microsoft product build under proprietary Microsoft licence with telemetry/branding
- **Platform:** GUI (Electron); Linux, Windows, macOS, web
- **Status:** Active (monthly releases)
- **Repo:** https://github.com/microsoft/vscode

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Electron code editor/IDE: Monaco editor component, extension host process, LSP/DAP, huge grammar/theme ecosystem. The mainstream rich-viewing expectation setter.

**For tam-view:** For tam-view: Boundary/anti-model for old hardware: shows what users may ask for (minimap, breadcrumbs, peek) at a footprint Tamlinux must not copy. LICENCE TRAP: 'VS Code is MIT' is false for the shipped product.

## Things to avoid

- Do not take the GUI/framework footprint as the terminal default; it is a boundary reference for the interaction idea only.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/microsoft/vscode
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Visual Studio Code`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified licence split from repo README.
