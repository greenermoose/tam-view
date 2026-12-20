# ImHex

## What it is

- **Category / scope:** hex-viewer / boundary (Tier 3 in this report series)
- **Languages:** C++
- **Principal developer:** WerWolv
- **Licence:** GPL-2.0-only, libimhex/UI libs LGPL-2.1
- **Platform:** Linux/macOS/Windows GUI (Dear ImGui)
- **Status:** Active; 1.38.x in 2026
- **Repo:** https://github.com/WerWolv/ImHex

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — GUI hex editor with custom C++-like Pattern Language (structs/unions/bitfields/endian/conditionals, auto-load by MIME/magic), node data preprocessor, diff, YARA, disassembler.

**For tam-view:** Boundary GUI, but Pattern Language is the key idea: tam-view could do Lua 5.5/5.4 format descriptions instead of inventing a language — check sandboxing/perf on old hardware.

tam-view has no hex mode. Byte-category colour and a read-only default are the lesson; editing by default is the anti-pattern.

## Things to avoid

- Licence: GPL-2.0-only, libimhex/UI libs LGPL-2.1 — treat as idea source only unless Fred accepts copyleft for that component; do not copy code without recording it in UPSTREAM.md/COPYRIGHT.
- Boundary scope in the survey: useful comparator, wrong default shape for a terminal viewer in tam-last.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/WerWolv/ImHex
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `ImHex`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language via GitHub README.
