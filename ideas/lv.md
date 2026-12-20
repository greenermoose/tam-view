# lv

## What it is

- **Category / scope:** general-pager / main (Tier 1 by lesson)
- **Languages:** C
- **Principal developer:** NARITA Tomio; GitHub mirror maintained by IWAMOTO Kouichi
- **Licence:** GPL-2.0-or-later
- **Platform:** Unix/Linux (historically MS-DOS ANSI terminals)
- **Status:** dormant upstream (4.51, 2004), distro-maintained
- **Repo:** https://github.com/ttdoda/lv (mirror, not the original repo)

## Ideas worth taking

- adopt (lesson) — Encoding is a viewing feature, not a preprocessing chore: `lv` decodes ISO-8859, ISO-2022, EUC, SJIS, Big5, HZ, and Unicode — even mixed encodings within one document — and can serve as an `iconv` replacement and ANSI-aware man pager. `tam-view` must not assume UTF-8 only; old files and logs on Fred’s machines will contain legacy encodings. Detection/transcoding before layout, with the detected encoding shown visibly, is the requirement this program proves necessary.
- consider — Mixed-encoding documents as a supported case with per-run fallback, not an error: degrade per segment, keep paging/search working on the decoded text.

## Things to avoid

- Dormant since 2004 and GPL-2.0-or-later via a mirror: reference the lesson, do not depend on or copy the code.
- Do not let encoding heuristics silently mangle text: show detected encoding, allow override, and keep raw bytes one toggle away (P2 raw mode).

## Where to look

- Mirror repo above; survey record: CSV row `lv`; research report general-pagers section.
- Companions: less.md (man/ANSI handling), col-b.md (overstrike), glimpse.md (escape policy).

## Verification

Homepage mirror, author, and GPL status verified in the survey; mirror is not the canonical upstream (flagged there). Not installed/inspected in this pass — starter lesson, check source before acting.
