# more (util-linux)

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** C
- **Principal developer:** Eric Shienbrood (Berkeley version); util-linux maintainers (current)
- **Licence:** BSD-4-Clause-UC / util-linux mixed — check the per-file header before any code reuse
- **Platform:** Linux (util-linux), other Unix variants
- **Status:** active as part of util-linux; installed here as `more from util-linux 2.42.4`, verified locally 2026-12-20
- **Repo:** https://github.com/util-linux/util-linux

The deliberately primitive forward pager: as little pager as still ships for decades, and the model for a rescue mode.

## Ideas worth taking

- adopt (P1) — Scroll forward through the primary screen and leave viewed text in place when returning to the shell. Held by `tam-view` from 0.0.1 (P01).
- adopt (P1) — Return when the visible page reaches the end of input. Held in spirit: `-E/--quit-at-eof` returns at EOF, though the default waits for `q` (P03).
- adopt (P1) — Keep backward movement and search familiar to `less` users. Held (P01).
- consider — A `more`-like rescue persona/mode for tiny or old machines and scripts expecting primitive paging: very small key set, no rendering, no highlighting, argv0-selected behaviour. The richer viewer should keep an escape hatch to this floor rather than forcing modes on a 80-column VT.

## Things to avoid

- Forward-only paging as the main model: no backward scroll or search is the limitation `tam-view` exists to remove (see pg.md for the historical fix attempt).
- Do not copy the persona-by-argv0 trick without a visible mode line: invisible state is the anti-pattern (see more-original-1978.md).

## Where to look

- Installed `more(1)` manual and `more --help` on this host (util-linux 2.42.4).
- Historical root: more-original-1978.md. Sibling lesson: pg.md.
- Survey record: `linux-text-file-viewers-2026-12-19.csv` row `more (util-linux)`.

## Verification

Licence is partial at file level (util-linux mixes licences); behaviour verified locally. Implementation in `tam-view` is original.
