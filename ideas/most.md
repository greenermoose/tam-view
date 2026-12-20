# most

## What it is

- **Category / scope:** general-pager / main (Tier 1)
- **Languages:** C (S-Lang library)
- **Principal developer:** John E. Davis
- **Licence:** GPL-2.0-or-later
- **Platform:** Unix, Linux, VMS, Windows (historical)
- **Status:** maintained, slow cadence (5.2.0 packaged in Arch per survey)
- **Repo:** https://www.jedsoft.org/most/index.html (upstream site/tarball; GitHub mirrors are not canonical)

## Ideas worth taking

- consider — Multiple windows and left/right scrolling in one pager: split views over one buffer (or two buffers), horizontal scroll as a mode with a visible column indicator. `tam-view` scrolls horizontally and chops long lines (`S`, P1) but has no split windows; diffnav.md’s pane pattern and multitail.md’s panes are the stronger forms.
- consider — Colour/truecolor with user keymaps/colours via an init file and a `less`-emulation rc: config that meets users where their muscle memory already is (page-spaceavenue.md precedence lesson).
- consider — A less-emulation mode as an explicit, named compatibility surface rather than silent partial support.

## Things to avoid

- S-Lang dependency and scripting heritage: Tamlinux config/scripting is Lua 5.5/5.4. Borrow keymaps/colours shape, not the runtime.
- GPL-2.0-or-later: idea source only unless Fred accepts copyleft; no code reuse without UPSTREAM.md recording.
- Repo is the upstream site, not a canonical GitHub clone; verify licence/features at jedsoft/Arch packaging, not mirrors.

## Where to look

- Upstream site above; survey record: CSV row `most` (verification notes flag the mirror issue).

## Verification

Arch/jedsoft licence and features verified in the 2026-12-19 survey. Not installed here; starter notes beyond the survey row.
