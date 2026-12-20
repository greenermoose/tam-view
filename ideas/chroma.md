# Chroma

## What it is

- **Category / scope:** adjacent-preprocessor / adjacent (Tier 3 in this report series)
- **Languages:** Go
- **Principal developer:** Alec Thomas and contributors
- **Licence:** MIT
- **Platform:** Terminal/pipe, library; cross-platform
- **Status:** Active (v3.1.1, Dec 2026)
- **Repo:** https://github.com/alecthomas/chroma

## Ideas worth taking

Verdicts below are proposals for Fred (`consider` unless noted), not recorded decisions. Survey wording is from the 2026-12-19 CSV row; see Verification.

- consider — Pure-Go Pygments port: lexers/styles/formatters modelled on Pygments, machine-translated lexer corpus, ANSI/HTML output, usable as library or chroma CLI, single static binary.

**For tam-view:** Shows the Pygments corpus can be ported to a fast native engine — evidence tam-view could have broad highlighting without Python. Go binary size/runtime still a cost on old machines; not Lua.

## Things to avoid

- Do not adopt the runtime as a default on old hardware: Python startup/memory cost. Borrow the behaviour, reimplement the seam.
- Adjacent scope in the survey: a distinct idea worth borrowing, not a viewer to adopt whole.
- Do not trust unbenchmarked performance/size claims in the survey row; measure on Fred's oldest machine before promising them (see Verification).

## Where to look

- Repo / project page: https://github.com/alecthomas/chroma
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `Chroma`, and the category section in `linux-text-file-viewers-research-2026-12-19.md`.

## Verification

Verified repo/licence/language via packagers.
