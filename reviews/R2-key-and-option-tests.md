# R2 · Key and option tests before the port

- **Date:** 2026-12-27
- **Reviewer:** Codex CLI 0.180.0, `gpt-6.2-sol`
- **Revision:** `ee57c6c7668fecf3d3e58f3f00c8f55d4ba883e9` (0.4.20)
- **Scope:** The key catalog and its tests against `handle_key`, the search,
  mark and colon prompts, and option parsing in `src/main.c`.

## Summary

The 135 existing catalog entries had tests. The review added coverage for
three key behaviors, made two option tests check precedence, and tightened
three assertions on existing behavior. The 0.4.21 viewer passed all of the
review cases.

## Findings

### 1. Three key behaviors lacked direct checks (low)

Backspace in `edit_query` must remove a complete UTF-8 character. Uppercase
and lowercase letters in `mark_index` must store independent positions. Esc
in `handle_key` must clear a count before the next command. The new tests
check the edited query and its result, recall both marks, and verify that
`:n` after canceling a count moves one file forward. Fixed in VT07.

### 2. The `=never` tests did not establish precedence (low)

Redirected output already suppresses color and OSC 8 by default. An accepted
`=never` option could have no effect and still pass the original checks.
Each test now sets `=always` first and checks that the later option suppresses
the corresponding escape sequence. Fixed in VT07.

### 3. Three assertions allowed the wrong screen state (low)

The `N` test could reuse the `n` message, the cross-file mark test accepted
its target anywhere on screen, and the single-file `:f` test could match the
normal footer. The tests now clear the first message, check the viewport's
first row, and require a filename-only message, respectively. Fixed in VT07.

## Verification

Each temporary viewer passed the smoke test. Its targeted test failed with
status 1 at the assertion below and passed against the normal viewer.

| Break | Observed failure |
| --- | --- |
| Backspace handles only ASCII | The multibyte character stays in the query |
| Uppercase and lowercase use the same mark slot | Recalling `a` lands at `A`'s position |
| Esc keeps the count | The status row still displays `2` |
| `--color=never` leaves the prior setting | Redirected output contains color escapes |
| `--hyperlinks=never` leaves the prior setting | Redirected output contains OSC 8 links |

`make test` and `make sanitize` passed, each with 77 key tests. `make prove`
detected all 140 breaks.

## Limits

The review covers terminal input and CLI behavior in the pre-port viewer.
The shared-interface port has its own acceptance checks.
