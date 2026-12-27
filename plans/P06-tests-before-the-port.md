# P06 · PH06 Test every key before the port

**Status:** Done 2026-12-27, 0.4.21. [VT07 review](../reviews/R2-key-and-option-tests.md).

## Goal

Tamlinux 0.9 moves `tam-view` to the shared interface in `libtam` (slice NB21
of the 0.9 plan). Before that, every key and option gets a test that fails when
it stops working. The slices write tests only; the viewer does not change.

Fred gives one prompt per session: **"Do the next work slice for tam-view."**
Muse can do VT01 to VT06. VT07 is a review by a different model.

## How it works

- `tests/keys.lua` lists every key and option: what it does, its slice, its
  test, and one small break in the source that the test must notice.
- `tests/test-keys.c` holds the new tests. Four are done, as examples:
  `smoke`, `link_tab` (a key), `colon_unknown` (a message) and
  `option_unknown` (an option without a terminal).
- `tests/pty-harness.h` holds the helpers: `OPEN`, `press`, `send_key`,
  `expect`, `bottom`, `quit`, `new_file`, `link_files`, `opened`, `run_piped`.
- `make prove` applies each break to a temporary copy and checks that the
  test fails there and passes on the real viewer. `make prove ONLY=<id>`
  does one entry.
- `make check-slice SLICE=<slice>` checks the rules and runs the tests for
  VT01 through VT06. VT07 runs the checks listed in its review entry.

## Doing a test-writing slice (VT01–VT06)

1. Read `work/WHATNOW`, this plan, `tests/keys.lua`, `tests/test-keys.c` and
   the helpers at the end of `tests/pty-harness.h`.
2. Name your session and claim the files. Muse has to set both names:

       export TAM_WORK_OWNER=muse TAM_WORK_SESSION="${MUSE_SESSION_ID:?}"
       tam-work begin --scope tests/keys.lua --scope tests/test-keys.c \
         --scope VERSION --scope ROADMAP.md --scope plans --scope work \
         --scope bugs --note 'tam-view VT01'

3. For each entry of your slice, in order:
   - Read KEYS in `README` for what the key should do.
   - Write one test. Name it after the entry, with `_` for `-`. Add it above
     the "Add new tests" line, and add `test = "<name>"` to the entry.
   - Run `make test`, then `make prove ONLY=<id>`. It must say `Proved 1`.
4. Write the records: Status of the slice below as
   `done YYYY-MM-DD, <version>`, the row and current version in `ROADMAP.md`,
   `VERSION`, `work/WHATNOW` and a new `work/W<n>-<name>`.
5. Run `make check-slice SLICE=<slice>`. Commit only when it says the slice is
   ready to commit. If it cannot pass, set the Status back to `todo`, say what
   is missing, and report it.
6. Make one commit for the slice, with a message that starts with the slice,
   such as `VT01: `. Run `tam-work finish`. Do not install anything.

## Rules for VT01–VT06

- Change only `tests/keys.lua`, `tests/test-keys.c`, `VERSION`, `ROADMAP.md`,
  this plan, `work/` and `bugs/`. Keep `src/`, the helpers, the older
  tests, `tools/` and the `Makefile` fixed during all seven slices.
- In `tests/keys.lua` add only `test` or `bug`, and only to your own slice.
- In `tests/test-keys.c` only add lines. A slice may add its own helpers there.
- Test what the key does: which text, line, file or link is shown. Leave out
  colors and exact layout, which the port will change.
- Never wait for time. `press`, `expect` and `bottom` wait for the viewer.
  After a lone Esc use `send_key` and then `expect` or `bottom`.
- Make each check able to fail. Text that was already on the screen before the
  key proves nothing: check it is not there first, or look for something new.
- If a key does not do what `README` says, do not write a test that accepts
  it. Write a record in `bugs/` (see `bugs/README-bugs`), set
  `bug = "bugs/B<n>-<name>.md"` in the entry, and tell Fred. Do not fix it.
- If the same check fails three times, stop, leave the slice `todo`, and
  report what you saw. Do the same if a break or a helper looks wrong.
- If a test cannot open a terminal or read `/proc`, the agent's sandbox may be
  the cause. Ask to run it outside the sandbox. Do not change the test.
- No Python. Use C, shell or Lua 5.5.

## Work slices

### VT01 — Links

- **Status:** done 2026-12-26, 0.4.15
- **Who:** agent
- **Needs:** nothing
- **Version:** 0.4.15
- **Work:** the 13 entries marked VT01: Tab and Shift-Tab, following with `o`
  and Enter, `#name` links, going back, and the messages. `link_files` makes
  the pages. The bottom row names the chosen link. For `tab-scroll`, write a
  page whose first link is below the screen.
- **Done when:** `make check-slice SLICE=VT01` passes.

### VT02 — The help guide

- **Status:** done 2026-12-26, 0.4.16
- **Who:** agent
- **Needs:** VT01
- **Version:** 0.4.16
- **Work:** the 14 entries marked VT02: every way to scroll and close help.
  Help has more lines than the 8-row screen, so scrolling shows.
- **Done when:** `make check-slice SLICE=VT02` passes.

### VT03 — Searching and marks

- **Status:** done 2026-12-26, 0.4.17
- **Who:** agent
- **Needs:** VT02
- **Version:** 0.4.17
- **Work:** the 11 entries marked VT03. For Esc and Ctrl-C, check that the
  prompt is gone, no message shows and the page did not move.
- **Done when:** `make check-slice SLICE=VT03` passes.

### VT04 — Several files

- **Status:** done 2026-12-26, 0.4.18
- **Who:** agent
- **Needs:** VT03
- **Version:** 0.4.18
- **Work:** the 8 entries marked VT04: the `:` commands, counts and messages.
  Use three files.
- **Done when:** `make check-slice SLICE=VT04` passes.

### VT05 — Moving and stopping

- **Status:** done 2026-12-26, 0.4.19
- **Who:** agent
- **Needs:** VT04
- **Version:** 0.4.19
- **Work:** the 12 entries marked VT05. For `esc-search`, pipe in text and
  leave the pipe open, so that the search has to wait; the Ctrl-C test in
  `tests/test-pty.c` ("Searching") shows how. Keep the Ctrl-C test apart from
  the others: 0.9 makes Ctrl-C mean Copy.
- **Done when:** `make check-slice SLICE=VT05` passes.

### VT06 — Options

- **Status:** done 2026-12-26, 0.4.20
- **Who:** agent
- **Needs:** VT05
- **Version:** 0.4.20
- **Work:** the 12 entries marked VT06. Test the effect, not only that the
  option is accepted: compare with a run without it. For `opt-no-color`, open
  a rendered page and check `t.screen.sgr_count`; the older test does not
  notice when `--no-color` stops working.
- **Done when:** `make check-slice SLICE=VT06` passes and no entry of
  `tests/keys.lua` is without a `test` or `bug`.

### VT07 — Review

- **Status:** done 2026-12-27, 0.4.21
- **Who:** an agent that is not Muse. Muse: do not do this slice. Tell Fred
  that VT01 to VT06 are done and that the review needs another model.
- **Needs:** VT06
- **Version:** 0.4.21
- **Work:** compare `tests/keys.lua` with `handle_key`, its prompt handlers
  and the options in `src/main.c`, and add what is missing. Read each new test
  for checks that cannot fail or that accept wrong behavior. Try five breaks
  that are not in the list. Fix the tests; record bugs in the viewer.
- **Result:** the [review](../reviews/R2-key-and-option-tests.md) adds five
  breaks to the catalog and tightens three existing assertions. All 140
  entries have a test that detects their break.
- **Done when:** `make test`, `make prove` and `make sanitize` pass, the
  review is in `reviews/`, and this plan is closed.

## Acceptance

- `make prove` reports nothing bad, and `todo` only for entries with a bug
  record.
- No commit of a VT slice changes `src/`.

## Dependencies

None added.

## Risks

- A test can lock in a bug. The `README` check, the bug records and VT07 guard
  against that.
- The port changes some keys on purpose, such as Ctrl-C. NB21 changes those
  entries and tests together and records why.

## Decisions

- Fred, 2026-12-26: Muse does this work, one slice for each prompt.

## Open points

- None.
