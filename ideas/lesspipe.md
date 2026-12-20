# lesspipe / LESSOPEN preprocessor

## What it is

- **Category / scope:** adjacent-preprocessor / adjacent (Tier 1 by leverage)
- **Languages:** shell/Perl (lesspipe)
- **Principal developer:** Wolfgang Friebel
- **Licence:** GPL-2.0-or-later
- **Platform:** Linux/Unix (`less` ecosystem)
- **Status:** legacy/stable, shipped with `less` ecosystem per survey
- **Repo:** see CSV row `lesspipe / LESSOPEN preprocessor`

## Ideas worth taking

- adopt (architecture) — Keep the pager dumb, put format work in a preprocessor chain: `LESSOPEN` names a pipe that converts compressed files, archives, and documents to text before the pager ever sees them, recursively. This separation is probably `tam-view`’s most Tamlinux-shaped seam: a Lua 5.5/5.4 dispatch (mime/magic → renderer → text/ANSI) composing with tam-glot converters, fail-soft to plain text, cacheable by size.
- consider — Recursion into archives/compression as a dispatch outcome, with the container visible (path inside archive) in the footer — `tam-view` footer already shows `<path> | L<n> …` (P04); archive members need that path honesty.
- reject (as-is) — Shell/Perl implementation and GPL code for a Tamlinux component; reimplement the dispatch shape in Lua, idea only from lesspipe itself.

## Things to avoid

- Every external converter invoked on hostile files is attack surface (pdftotext.md/Poppler GPL-and-security note, archive tools): explicit allow-list, no shell interpolation, subprocess timeouts, plain-text fallback. This policy decision is Fred’s open question 5.
- Preprocessing must not change pipeline/streaming honesty: early quit and SIGPIPE behaviour stay the pager’s (less.md).

## Where to look

- Survey record: CSV row `lesspipe / LESSOPEN preprocessor`; research report ideas 10–11 and preprocessing section.
- Companions: ranger-scope-sh.md (same idea, file-manager layer), yazi-preview.md (Lua form), mcview.md, zless.md, atool.md.

## Verification

Starter notes from the survey’s primary pass (GPL-2.0-or-later, author, recursive-conversion behaviour); source not re-inspected in this pass — check lesspipe docs before acting.
