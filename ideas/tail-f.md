# tail -f / -F (GNU coreutils)

## What it is

- **Category / scope:** log-viewer / main (Tier 1)
- **Languages:** C
- **Principal developer:** GNU coreutils project
- **Licence:** GPL-3.0-or-later (coreutils)
- **Platform:** Linux/Unix
- **Status:** active, ubiquitous baseline; installed here as GNU coreutils `tail 9.12`, verified locally 2026-12-20
- **Repo:** https://git.savannah.gnu.org/cgit/coreutils.git (per survey; canonical URL flagged partial there)

## Ideas worth taking

- adopt (baseline) — `-F` follow-by-name with retry across rotation/recreation vs `-f` follow-by-descriptor. `tam-view` watch already handles appends, truncation, atomic-save replacement, and path reappearance (P05); the `-f`/`-F` distinction should be named explicitly in any log-mode design so rotation semantics are a choice, not an accident.
- adopt (baseline) — `-n`/`-c` initial slice (start N lines/bytes from the end) and multi-file `==> file <==` headers. `tam-view` has `Ng` jump and `:n` multi-file navigation (P01); slice-on-open and per-file headers are the log-mode forms.
- consider — `--pid` death watch: stop following when a watched process dies. Relevant to following build/command output in `tam-last` windows.

## Things to avoid

- Do not lose `tail`’s predictability: a richer viewer that buffers, reorders, or silently drops lines breaks the baseline scripts depend on.
- Follow must be a visibly labelled state with a stop key (`F` / Ctrl-C in `tam-view`, P5), never a silent mode.

## Where to look

- Installed `tail --version` (9.12) and `tail(1)` manual on this host.
- Survey record: CSV row `tail -f / -F (GNU coreutils)` (verification flagged partial for repo/licence at survey time).

## Verification

Local version verified 2026-12-20. Repo URL and exact licence scope remain as flagged in the survey — partial, verify before reuse (GPL: idea source only in any case).
