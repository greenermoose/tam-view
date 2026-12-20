# page (spaceavenue)

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** Rust
- **Principal developer:** spaceavenue (handle; real name unverified — partial)
- **Licence:** MIT
- **Platform:** Linux, Windows compatibility claimed
- **Status:** active/new (0.8.0 on crates.io, Dec 2026 per survey)
- **Repo:** https://github.com/spaceavenue/page

Not to be confused with page-i60r.md (the Neovim-based pager of the same name).

## Ideas worth taking

- consider — Lazy newline indexing with chunked reading: “instantly open large files” by indexing newlines on demand rather than loading or pre-scanning whole files. Directly relevant to a `tam-view` large-file budget; pair with glimpse.md’s in-place reading.
- adopt (design lesson) — Config precedence `defaults → config → $LESS → CLI`, with `$LESS` parsed so `PAGER=page` mostly works despite a different CLI. This is the honest compatibility layer `tam-view` should evaluate (see less.md): document the subset, show unsupported options visibly.
- consider — `--print-if-fits` (print to the terminal if input fits one screen): quit-if-one-screen as an explicit, composable flag rather than a hidden default.
- consider — Follow mode for both stdin and files including truncation/rotation handling, and Unicode-aware wrap modes (soft/hard/off with horizontal scroll). `tam-view` holds watch/follow (P5) and chop/scroll (P1); rotation semantics are the check.
- consider — Regex/literal search with variable case sensitivity and highlighting, filter mode built on search. `tam-view` search is case-sensitive by design (README); smart-case needs Fred’s view before adoption.

## Things to avoid

- Do not rely on the `.deb`/`.rpm` release artefacts or Windows support for a Tamlinux/Arch default; source build only.
- Young project (0.8.x): do not treat README performance claims as measured. Unbenchmarked here.
- Platform/author depth is partial in the survey; verify before any dependence.

## Where to look

- Repo README (inspected 2026-12-20): https://github.com/spaceavenue/page — Features list includes lazy newline indexing, `$LESS` parsing, follow with truncation/rotation, and `--print-if-fits`.
- Survey record: CSV row `page (spaceavenue)`.

## Verification

README and MIT licence verified 2026-12-20; author/platform depth partial per survey. Nothing run-tested.
