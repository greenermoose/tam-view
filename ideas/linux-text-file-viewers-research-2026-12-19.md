# Linux Text File Viewers — Market Research for tam-view

**Date:** 2026-12-19
**Companion spreadsheet:** `linux-text-file-viewers-2026-12-19.csv` (same directory)
**Scope in one line:** Terminal-first programs with interesting ideas for what a text file viewer should do on Linux — general pagers, cat/pager hybrids, log/follow viewers, structured-data and tabular viewers, markdown/man/document viewers, hex/binary viewers, diff/source viewers, and editor-as-viewer/embedded previews — plus separately counted boundary (GUI, text browsers, presentation/DB tools) and adjacent (query tools, converters, preprocessors, baselines, pager libraries) comparators.

## Executive summary

- **160 rows total = 72 main + 31 boundary + 57 adjacent**, script-verified against the CSV (see Verification).
- Fred named the component **tam-view** on 2026-12-19 and chose its centre of gravity: **a richer viewer, not merely a faithful less replacement**. Structured-data and hex viewers are confirmed main scope; log viewers stay main scope by default; no must-not-miss or ruled-out programs were specified. Lessons below are proposals for tam-view, not decisions.
- **less is the baseline comparator, verified, not assumed**: it is still actively maintained by its original author Mark Nudelman, and its combination — backward scrolling without reading all input first, regex search, marks, `&` filtering, header freezing, mouse, OSC 8 hyperlinks, `LESSOPEN` preprocessing, quit-if-one-screen — is the floor a richer viewer must not regress. But no single program is the richer viewer: the ideas are split across **moor** (zero-config highlighting + filtering), **ov** (header/column/follow/exec modes, deliberately no highlighting), **lnav** (log format detection, merged timeline, error index, SQL query), **jless/fx/vy** (structured folding + live query), **csvlens/pspg/VisiData** (tabular freeze/filter/select), **glow/frogmouth** (rendered markdown, TOC/history/bookmarks), **hexyl/heh/ImHex** (byte-category colour, inspector panels, pattern descriptions), **delta/difftastic/diffnav** (diff rendering + file-tree navigation), and **mcview/ranger scope.sh/yazi** (embedded preview dispatch).
- The strongest single design lesson: **tam-view is probably modes over one text object, not one pager** — plain/streaming, structured tree, table, log timeline, hex, diff, rendered document — with a visible mode/context line, search/marks/folding shared across modes, and a preprocessor dispatch (lesspipe/scope.sh model) so format work lives outside the viewport core. Emacs view-mode is the cleanest statement of viewing as a transient state with return-to-where-you-were semantics.
- The `$PAGER`/man-page contract should be treated as a **floor to evaluate explicitly, not an assumed requirement** (see its own section): quit-if-one-screen, `$LESS` parsing (spaceavenue/page), ANSI/manpage escape handling, and plain-cat-when-piped (bat) are cheap to honour and buy drop-in adoption; full less key/option compatibility is a much larger promise.
- Lua seam: several attractive references embed the wrong Lua or another language entirely — Neovim/nvimpager (Lua 5.1/LuaJIT, conflicts with Fred's Lua 5.5-written-5.4-compatible rule), fblog (mlua pulling LuaJIT crates), qsv (Luau), fx (JavaScript), VisiData (Python expressions), Pandoc (Lua 5.4, so filters must stay 5.4-compatible). Compatible references exist: yazi preview plugins are Lua 5.4, Lite XL builds on Lua 5.4. tam-view's filter/preview/format-description seam should be PUC Lua 5.5/5.4 by design, borrowing UX, not bindings.
- Old-hardware filter is decisive: small C tools (less, most, pspg, mandoc, lowdown, md4c, hexedit) and single-binary Rust/Go tools (moor, ov, jless, csvlens, hexyl, delta) are plausible defaults or close models; Python/Textual (frogmouth, VisiData, rich-cli), Electron (VS Code), Qt/KDE GUI hex tools, and tree-sitter parser bundles (difftastic) are idea sources, not defaults. Nothing here was run-tested on Fred's Arch; all performance/footprint claims are project or packaging claims, unbenchmarked.
- Licence is a first filter: VisiData GPL-3.0, mdfried/presenterm-era GPL, Poppler GPL (subprocess only, never link), humanlog's proprietary code in official binaries, VS Code product-vs-Code-OSS, moor's NOASSERTION licence detection, and util-linux mixed per-file licences are all flagged in-row.

### Counts (reconciled with the CSV)

| Category | Rows | Main | Boundary | Adjacent |
|---|---:|---:|---:|---:|
| general-pager | 13 | 8 | 1 | 4 |
| historical-pager | 4 | 2 | 1 | 1 |
| cat-pager-hybrid | 5 | 2 | 0 | 3 |
| pager-library | 5 | 0 | 0 | 5 |
| log-viewer | 24 | 8 | 6 | 10 |
| structured-viewer | 7 | 7 | 0 | 0 |
| tabular-viewer | 6 | 6 | 0 | 0 |
| structured-adjacent | 15 | 0 | 3 | 12 |
| markdown-viewer | 8 | 5 | 3 | 0 |
| man-info-viewer | 7 | 4 | 0 | 3 |
| document-adjacent | 9 | 0 | 0 | 9 |
| hex-viewer | 16 | 13 | 3 | 0 |
| diff-viewer | 9 | 7 | 1 | 1 |
| source-viewer-adjacent | 2 | 0 | 0 | 2 |
| editor-viewer | 8 | 5 | 3 | 0 |
| embedded-preview | 5 | 5 | 0 | 0 |
| boundary-gui | 6 | 0 | 6 | 0 |
| boundary-text-browser | 4 | 0 | 4 | 0 |
| adjacent-baseline | 1 | 0 | 0 | 1 |
| adjacent-preprocessor | 6 | 0 | 0 | 6 |
| **Total** | **160** | **72** | **31** | **57** |

74 of 160 rows carry a partial-verification flag in `verification_notes` (typically developer real name, language split, licence suffix, or canonical repo not primary-verified in this pass). 11 rows record `repo_url` as an explicit "none public (...)" note rather than inventing a URL: more (original, 1978), cr3, pager (Rust crate), pager2, moins, unbuffer (Expect), dhex, Okteta, GNU Global (gtags), Links, and atool. A few further rows (most, mandoc, vipe, cscope) link the official project page where no canonical clone URL was verified; that is flagged in-row.

## Scope, method, and limits

**Fred's answers applied:** component name **tam-view**; centre of gravity a **richer viewer** (less/more remain baseline comparators, strict less-clone compatibility is not the goal); **structured-data and hex viewers confirmed main scope**; log viewers main scope by default (Fred did not mention them); no must-not-miss/ruled-out programs specified.

**Defaults used otherwise:** terminal-first main scope as in the table; GUI viewers/editors, text browsers, presentation tools, and database TUIs as a small flagged boundary; query engines, converters, syntax highlighters/preprocessors, cat/head/tail baselines, and pager libraries as adjacent, included only where they carry a distinct viewer-design idea. Historical/dead/influential programs (original more, cr3, pg, lv, glogg, mdcat original, frogmouth) are included and marked as such in `status`, not presented as current options. Long tail sampled, not a census; trivial cat clones excluded.

**Tamlinux context applied throughout:** Arch-based Wayland desktop for old computers; Fred's own compositor tam-pane (running); tam-last terminal; Lua 5.5 written 5.4-compatible unless a 5.5 feature is needed; three monitors with home/business/Rotary window sets and a want for visible applied state (hence the emphasis on visible mode, filter, error, and dropped-line counts); no Hyprland installed on any Fred machine. File conversion is tam-glot and credentials tam-ring in prior catalogs; tam-view lessons are framed to compose with, not duplicate, those.

**Method:** six parallel research clusters by category, verified against primary sources (repo README/LICENSE, project site, Arch/other distro packaging) as far as feasible, then integrated, deduplicated (mcview, rich-cli, and Pygments each appeared in two clusters; kept once), category-normalised (log subcategories folded into log-viewer), and script-verified. Developer/language/repo/licence were not invented; gaps are flagged in-row. Original author vs current maintainer is distinguished where it matters (less/Mark Nudelman, mdcat original vs BIRSAx2 fork, kubetail Bash original vs Go dashboard, hexcurse vs hexcurse-ng, moar renamed moor).

**Limits:** sampled long tail, not a census; nothing run-tested in this VM or on Fred's Arch — every speed/size claim (ov larger-than-memory, hl/angle-grinder throughput, glimpse responsiveness, moor snappiness, difftastic quality) is a project claim, unbenchmarked; status/activity often inferred from packaging; several principal developers are handles only; licence only-vs-or-later suffixes frequently disagree between upstream and distros and are flagged, not resolved. Name collisions are a real hazard in this field (two `page` pagers, `hx` hex editor vs Helix, `tv` tidy-viewer, `delta` binary vs git-delta package, riff binary vs riffdiff crate) and are disambiguated in-row.

## Category findings

### General pagers and historical predecessors (13 + 4)

less (Mark Nudelman, C, GPL-3.0-or-later OR Less License) remains the floor: streaming, backward scroll, search, marks, `&` filter, header freeze, OSC 8, `LESSOPEN`. more (util-linux) and pg show how little a pager can be and still ship for decades; original more (Daniel Halbert, 1978) and its Berkeley predecessor cr3 are historical rows. most (John E. Davis, C/S-Lang, GPL-2.0-or-later) adds multiple windows and horizontal scrolling with a less-emulation rc; lv (NARITA Tomio, dormant since 2004, distro-maintained) is the encoding lesson — ISO-2022/EUC/SJIS/Big5/HZ mixed in one document, a warning against UTF-8-only assumptions.

The modern general pagers split the richer-viewer space: **moor** (formerly moar, Johan Walles, Go) is zero-config less-like paging with Chroma syntax highlighting by default, incremental `&` filtering, background reading, and an embedding API; **ov** (Noboru Saito, Go, MIT) deliberately omits highlighting and instead offers fixed header lines/columns, column mode, follow/watch/exec modes, multi-colour highlights, and compressed-file handling; **glimpse** (Go, GPL-3.0-or-later, young) reads regular files in place for huge files/endless lines and preserves OSC 8 links across wrapping; **page** (spaceavenue, Rust) does lazy newline indexing and parses `$LESS` so `PAGER=page` mostly works. ovcs (client/server ov), gum pager, vipe (edit a pipe in $EDITOR), and unbuffer (pty allocation) are adjacent: together they suggest tam-view as a persistent per-workspace service receiving pipes from many tam-last windows, not only a one-shot pager. page (I60R) is boundary: a Neovim-based pager, inheriting LuaJIT/5.1.

### Cat/pager hybrids and pager libraries (5 + 5)

bat (David Peter, Rust, MIT OR Apache-2.0) defines the hybrid contract: highlight, git gutter, line numbers, page only if output exceeds the screen, and behave as plain cat when piped. ccat, prettybat (bat-extras), rich-cli (Python), and aha (ANSI-to-HTML) are adjacent variants; rich-cli's Python startup cost is the old-hardware trap. Pager libraries — minus (async, embeddable, used by jj), riffle, pager, pager2, moins — matter because tam-view may be a library/mode inside other Tamlinux tools (tam-last scrollback, file-manager preview, tam-clam output) as much as a command; minus's feed-data-while-running model fits following streams.

### Log and follow viewers (24)

**lnav** (tstack, C++, BSD-2-Clause) is the reference richer log viewer: format auto-detection, decompression, many files merged by timestamp, follow across renames and new files in a directory, error/warning index with jump keys, JSON-lines pretty-printing, SQLite/PRQL queries over messages, histogram, journalctl JSON fields. Its footprint (SQLite, PCRE2, libarchive) is the old-hardware question. MultiTail (Folkert van Heusden, C) is the multi-window follow classic, with a messy licence history (GPL-2.0 → Apache-2.0 → MIT by version; verify at pinned version). hl, tailspin (tspin), fblog, humanlog, ccze, grc/grcat, and pino-pretty are the structured-log rendering family: field-aware JSON/logfmt layout with pass-through of unrecognised lines. fblog's small Lua filter expressions over sanitised field names, with `--print-lua` transparency, is the closest Lua-seam reference — but its mlua build pulls LuaJIT crates, conflicting with the 5.5/5.4 rule. humanlog's official binaries include proprietary query-engine code despite an Apache-2.0 repo: do not ship official binaries as Apache-2.0.

Gonzo (2025, Go) adds glanceable severity/timeline/word-frequency panels beside the stream; angle-grinder (agrind) adds live aggregation but silently drops non-matching parse lines — tam-view should show dropped/filtered counts visibly, matching Fred's visible-state preference. journalctl and tail -f/-F are baselines whose rotation semantics (follow by name vs descriptor) must not be lost. klogg/glogg (Qt GUI), Logdy/frontail/log.io/Dozzle (web), GoAccess, stern/kubetail (Kubernetes), swatchdog, and Logwatch are boundary/adjacent: useful ideas (colour+prefix multiplexing, web sharing), wrong defaults for a local terminal viewer.

### Structured-data and tabular viewers (7 + 6, plus 15 adjacent)

jless (Paul Julius Martinez, Rust, MIT) is the closest structured-mode model: less-like keys over a folding JSON/YAML tree, line vs data mode, visible path context. fx (Anton Medvedev, Go, very active, v40 in 2026) adds live in-viewer query with completion — browse first, then query — but in JavaScript; borrow the UX, use Lua. vy (2026, Rust/jaq) is the freshest model: JSON+YAML tree, subtree focus, side-by-side query results, NDJSON as separate documents; it reads whole input first, a large-file caution. jnv, jqp, json-tui, and jid complete the interactive-query family.

Tabular: csvlens (Rust, in Arch Extra) is less-for-CSV with frozen headers, wide-table horizontal scrolling, filter-as-you-type, and a library-crate split; pspg (Pavel Stehule, C/ncurses, BSD-2-Clause) is the pager-heritage table viewer — freeze rows/columns, block selection to clipboard, mouse, tiny footprint; VisiData (Saul Pwanson, Python, GPL-3.0) is the richest tabular reference (loaders, pivot/aggregate, replayable command log) and the biggest licence/Python-expression trap. tidy-viewer (tv), csview, and tabview round out the set. Adjacent query/conversion tools (jq, jaq, yq, dasel, gron, jc, Miller, xan, qsv, csvkit, Taplo, XMLStarlet) and boundary DB TUIs (Harlequin, rainfrog, DuckDB CLI) are idea sources for the query seam; qsv embeds Luau, not PUC Lua — do not adopt its scripting seam. jq's licence is composite (MIT code, CC BY 3.0 docs, ICU/dtoa notices; GitHub NOASSERTION).

### Markdown, man/info, and document viewers (8 + 7 + 9 adjacent)

glow (Charm, Go, MIT) is the popular rendered-markdown model: styled stdout plus a TUI discovering markdown under the current directory/repo, themes, remote README fetching — tam-view should be local-first, skip the cloud stash, and keep a raw-source toggle glow lacks as a first-class view. frogmouth (Textualize, Python, apparently unmaintained) is the navigation reference: TOC sidebar from headings, back/forward history, bookmarks, link-following across a doc tree. mdcat original is archived (maintained fork BIRSAx2/mdcat); its per-terminal capability matrix and argv[0] mdcat/mdless split are the lessons. mdfried shows the rich end — genuinely bigger headings via kitty/sixel/iTerm2 graphics with chafa fallback — and the trap: graphics protocols tam-last may not speak, image decoding budgeted for old CPUs. mdless (Ruby), and boundary presenterm/patat/slides (presentation tools) complete the category.

man-db (Colin Watson, C) is what Arch inherits: roff source → groff → pager, whatis index, SEE ALSO cross-references; tam-view should interoperate, not replace it. mandoc (Kristaps Dzonsons/Ingo Schwarze, C, ISC) is the small semantic alternative: parse once into a document tree, render terminal/HTML/PDF/markdown, validate input. info/pinfo cover Texinfo's node/link model; tealdeer (tldr), cheat, and navi are adjacent help viewers, honestly classified. Adjacent engines: lowdown (ISC, C, terminal output) and md4c (MIT, single-file C) are the clean old-hardware markdown-engine candidates, neither embedding Lua; pandoc embeds Lua 5.4; pdftotext/Poppler is GPL and security-sensitive — subprocess only; chafa is the image-to-text fallback; amfora/offpunk/newsboat carry link/history/feed navigation ideas (offpunk licence changed BSD→AGPL).

### Hex/binary and diff/source viewers (16 + 9 + 2 adjacent)

Hex: hexyl (David Peter, Rust) colours by byte category (NULL, printable, whitespace, other ASCII, non-ASCII) — the model for tam-view hex mode colour. xxd, od, and hexdump (util-linux) are the dump baselines, hexdump's format strings the programmable-dump idea. heh (Rust, alpha, no-backup warning) and hx (Kevin Pors, C99) add nibble-cursor editing and data-type inspector panels; the anti-pattern is editing by default — tam-view hex should be read-only unless editing is explicit. hexedit reads a piece at a time so devices/huge files work, with sector mode; vbindiff does side-by-side binary diff but documents a ~4 GB ceiling — 64-bit offsets are load-bearing. hexcurse (vs hexcurse-ng fork), dhex, bvi, hexer, and ht (HTE) are the older editor/viewer lineage; bvi's licence is reported GPL-2 vs GPL-3.0-or-later by source. Boundary GUI: ImHex (GPL-2.0-only) whose Pattern Language (structs/unions/bitfields/endian/conditionals, auto-load by magic) is the key idea — tam-view could do Lua 5.5/5.4 format descriptions instead of inventing a language, sandboxed, with plain hex fallback; GHex and Okteta are the GNOME/KDE GUI references.

Diff: delta (Dan Davison, Rust, MIT) is the pager-filter architecture — stdin in, ANSI out, less underneath — with word-level diff, side-by-side, hyperlinks, hunk navigation; riff (Johan Walles, Rust) refines changed parts of lines with OSC 8 hyperlinks to source; difftastic does structural tree-sitter diff (human-only output, no patches) at parser-bundle cost; diffnav adds a GitHub-like file-tree pane over delta rendering — directly relevant to navigating many files. colordiff, icdiff, and diff-so-fancy are the older colourisers; diffoscope (adjacent) diffs archives/binaries recursively; Meld is boundary GUI. cscope and GNU Global (adjacent) carry symbol-index navigation ideas for source viewing.

### Editor-as-viewer, embedded preview, boundary, and preprocessors (8 + 5 + 6 + 4 + 1 + 6)

view/vim -R, nvimpager, vimpager, Emacs view-mode, and nano --view show viewing as an editor mode: the wrapper/config layer (strip chrome, no swap, q to quit, handle stdin/ANSI/manpages) is the work. nvimpager inherits Neovim's Lua 5.1/LuaJIT — flagged conflict. Neovim, vis (Lua ≥5.2 + LPeg, 5.5 unverified), and Helix are boundary editor engines. Embedded previews are main scope because the idea is distinct: mcview (argv[0] multi-call binary, hex/text toggle, magic external filters), ranger scope.sh (user-editable dispatch: file, width, height, exit codes for cache/redraw — the strongest preview contract), lf previewer, yazi preview (async, Lua 5.4 plugins, preloading), vifm :view.

Boundary GUI (GNOME Text Editor, Kate/KWrite, Mousepad, Lite XL, zathura, VS Code) and text browsers (w3m, Lynx, Links, ELinks) are small flagged sets: w3m upstream is fragmented across forks, ELinks Lua is build-dependent (5.1–5.5, historically LuaJIT), VS Code's shipped product is proprietary despite MIT Code-OSS. Adjacent baselines/preprocessors: cat/head/tail, lesspipe/LESSOPEN (Wolfgang Friebel, shell/Perl, GPL-2.0-or-later — recursive conversion of compressed files, archives, documents before the pager sees them; the pager stays dumb, a filter chain does format work), Pygments/pygmentize, Chroma, Highlight (André Simon, C++ with Lua definition scripts, embedded Lua version unverified), atool archive listing (licence label conflict, dormant), and the zless/zcat family.

## Ideas that matter most for tam-view (proposals)

1. **Modes over one text object, visibly labelled.** Plain/streaming, structured tree (jless/fx/vy), table (csvlens/pspg), log timeline (lnav), hex (hexyl/heh), diff (delta/diffnav), rendered document (glow/frogmouth) — sharing search, marks, folding, and a visible mode/context/path line. Emacs view-mode's return-to-where-you-were semantics and Fred's visible-tags preference both point the same way: never make the user remember which mode, filter, or file they are in.
2. **Streaming stdin vs seekable files are different problems; design both.** less/glimpse/page show lazy indexing and in-place reading for huge files and endless lines; vy/jless-style whole-input loading is simpler for structure but fails the huge-file/old-hardware test. A richer viewer needs a stated budget per mode (what is indexed, when, at what RSS) and graceful degradation, not a silent load-everything.
3. **Follow mode as a first-class state.** tail -F rotation semantics, lnav rename/new-file following, ov follow/watch/exec, minus async feeding, ovcs persistent server. Logs, build output, and tam-clam pipelines all want a viewer that stays open and visibly shows following/paused, new-line counts, and error/warning index jumps (lnav e/E).
4. **Search, highlight, filter, fold — with visible counts.** Regex search, multi-colour highlights (ov), incremental `&` filtering (less/moor), folding (jless, editor view modes), and — the angle-grinder negative lesson — always show how many lines are hidden/filtered/dropped. Filtering that silently discards is a correctness hazard in logs.
5. **Structure and tables need freeze panes and selection, not just colour.** Fixed header lines/columns (ov, csvlens, pspg), column mode, horizontal scrolling of wide tables, block selection to clipboard (pspg; Wayland clipboard under tam-pane to design), sort/filter/aggregate only where cheap (VisiData is the ceiling, not the default).
6. **Wrapping, horizontal scroll, and endless lines.** most's left/right scrolling, glimpse's single-endless-line handling, OSC 8 links preserved across wrap, mdcat's per-terminal capability matrix. tam-last capability probing with designed text fallback beats emitting broken escapes.
7. **ANSI/OSC 8 and hostile input.** Piped colour, hyperlinks, manpage overstrike, and escape sequences in untrusted files/logs are both features and attack surface. A stated policy — pass through, sanitise, or render — per source (file, pipe, log, archive member), with binary detection and encoding transcoding (lv) before display.
8. **Syntax highlighting cost is a budget, not a default assumption.** moor/Chroma, bat/syntect, difftastic/tree-sitter, Highlight/Pygments/Chroma preprocessors: highlighting large files on old CPUs needs size/line-length cutoffs, incremental or viewport-only highlighting, and a plain fallback that is visibly plain. Unbenchmarked here; measure on Fred's slowest machine before promising.
9. **Multiple files/buffers, marks, history, TOC.** diffnav file tree, frogmouth TOC/history/bookmarks, lnav merged timeline, most multiple windows, less marks, ovcs one viewer many pipes. For Fred's home/business/Rotary sets, a persistent tam-view per set receiving pipes is a concrete candidate shape.
10. **Filters, pipe-out, and preprocessing dispatch.** lesspipe/LESSOPEN and ranger scope.sh are the same idea at two layers: type dispatch → external renderer → text/ANSI, recursive into archives/compression, fail-soft to plain text, cacheable by size. A Lua 5.5/5.4 version of this dispatch, with a security review of every converter invoked on hostile files (Poppler GPL/subprocess-only, archive tools, document converters — composing with tam-glot), is probably tam-view's most Tamlinux-shaped seam. Pipe-out (send selection/range to a command, vipe-style edit-in-place) and exit codes (scope.sh cache/redraw contract) belong in the same design.
11. **Mouse and accessibility.** less/ov/pspg mouse support, click-to-follow OSC 8, scroll-wheel semantics in tam-last, and a keyboard-complete path for every mouse action. Screen-reader/plain-text degradation (bat plain-when-piped, chafa fallback) should be designed, not accidental.
12. **Lua scripting seam, PUC 5.5/5.4.** Filter expressions (fblog UX, not its LuaJIT binding), preview dispatch (scope.sh shape, yazi Lua 5.4 plugins), format descriptions (ImHex Pattern Language shape), key bindings/macros. Sandboxing, instruction/time limits, and `--print-lua`-style transparency for generated code. Flagged conflicts: Neovim/nvimpager LuaJIT 5.1, fblog LuaJIT crates, qsv Luau, ELinks build-dependent Lua, Highlight unverified Lua, vis Lua ≥5.2 unverified at 5.5, Pandoc Lua 5.4.
13. **Old-hardware budgets stated per mode.** Binary size, RSS, startup, huge-file behaviour, highlighting cutoff, image/graphics fallback. Small C (pspg, mandoc, lowdown, md4c, hexedit) and single-binary Rust/Go are the plausible implementation references; Python/Textual/Electron/Qt GUI tools are idea sources only.

## The $PAGER / man-page contract — floor to evaluate

Because tam-view's centre of gravity is a richer viewer, strict less compatibility is not assumed. The contract worth evaluating explicitly, cheapest first:

- **Plain when piped, paged only on a TTY** (bat): near-zero cost, prevents breaking scripts.
- **Quit-if-one-screen** (less `-F`, bat auto-paging): small cost, large daily-life win; interacts with follow mode and must be visibly off when following.
- **ANSI colour and manpage overstrike handling** so `man`, `git log`, and coloured tool output render correctly when tam-view is `$PAGER`/`$MANPAGER`: moderate cost, mostly escape-policy design.
- **`$LESS` parsing / less key subset** (spaceavenue/page): buys drop-in adoption for existing muscle memory and scripts; full option compatibility is a large, open-ended promise — a documented subset with visible "unsupported option" behaviour is the honest version.
- **Exit codes and stdin/seekability honesty**: scripts depend on pager exit status and on not consuming more input than needed; a richer viewer that buffers everything changes pipeline behaviour (SIGPIPE, `yes | tam-view`, early quit).

Recommendation as proposal only: honour the first three, document a `$LESS` subset, and treat anything beyond as Fred's explicit decision once tam-view's mode design exists.

## Closest comparators / candidates to beat

- **less** — baseline floor (streaming, search, marks, filter, preprocessing, quit-if-one-screen). Beat it by adding modes, not by regressing it.
- **moor** — closest modern general-pager model (zero-config highlighting + filtering). Beat on footprint and structure/log/hex modes it lacks.
- **ov** — header/column/follow/exec modes. Beat by adding the highlighting ov deliberately omits.
- **lnav** — richer log reference. Beat on footprint/simplicity; match format detection, merged timeline, error index.
- **jless + fx/vy** — structured folding + live query. Beat by unifying JSON/YAML/NDJSON with pager keys and a Lua query seam, without whole-input loading where avoidable.
- **csvlens + pspg** — tabular freeze/filter/select. VisiData is the richness ceiling, not the target.
- **glow + frogmouth** — rendered markdown + TOC/history/bookmarks. Beat with raw/rendered toggle and local-first design.
- **hexyl + heh + ImHex (boundary)** — byte-category colour, inspector panels, pattern descriptions in Lua.
- **delta + diffnav** — diff rendering + file-tree navigation, as a mode rather than a filter under less.
- **mcview / ranger scope.sh / yazi preview** — embedded preview dispatch contract for Tamlinux file management.

## Licence traps worth recording

less dual GPL-3.0-or-later OR Less License (choose and record); moor NOASSERTION detection vs BSD-2-Clause/BSD-2-Clause-Views packaging; bat/minus/riffle dual MIT OR Apache-2.0 with single-licence badges; util-linux mixed per-file licences including BSD-4-Clause-UC advertising clause in places; VisiData GPL-3.0 (innermost vdtui.py historically MIT — check current tree); Poppler GPL, subprocess only; humanlog proprietary code in official binaries; VS Code product proprietary vs Code-OSS MIT; MultiTail and GoAccess licence-history variance; atool GPL-2.0-or-later headers vs GPL-3.0-or-later packaging; offpunk BSD→AGPL change; patat GPL-2.0 only-vs-or-later conflict; jq composite MIT/CC BY 3.0/ICU; qsv/xan MIT OR Unlicense without a plain LICENSE file; ImHex GPL-2.0-only with LGPL plugin libraries; Okteta multi-licence bundle; aha LGPL-2.0-or-later OR MPL-1.1 (elect the LGPL arm if combined). GPL rows throughout are idea sources unless Tamlinux accepts copyleft for that component — a Fred decision, not assumed here.

## Open questions for Fred

1. Must-not-miss / ruled-out programs? (Still open; none specified, defaults used.)
2. Log viewers confirmed main scope by default — keep, or move to boundary? (Structured-data and hex are confirmed main.)
3. Which modes are in tam-view's first version — plain + structured + hex, or log/table/markdown/diff as well — and which are separate tools that pipe into it?
4. $PAGER contract: honour plain-when-piped + quit-if-one-screen + ANSI/manpage handling, with a documented `$LESS` subset — or aim for fuller less compatibility, or none?
5. Preprocessing dispatch: Lua table in tam-view (lesspipe/scope.sh shape) composing with tam-glot converters, and what is the hostile-file policy for external converters?
6. Highlighting engine and budget: viewport-only with size cutoffs, which grammar set, and what happens visibly when highlighting is skipped?
7. Persistent tam-view server per window set (ovcs shape) vs one-shot pager per invocation, or both?
8. GUI boundary: is there a Tamlinux GUI viewer sibling to tam-view, or is tam-view terminal-only in tam-last?
9. Editing: strictly read-only (hex included), explicit edit mode, or hand off to an editor (vipe shape)?

## Verification

CSV parsed with Python's `csv` module after writing: 160 rows, scope split 72 main / 31 boundary / 57 adjacent, category counts exactly as the table above, no duplicate names, no empty required fields, every `repo_url` either a well-formed http(s) URL or an explicit "none public (...)" note (11 rows), every `tamlinux_relevance` mentioning tam-view, 74 rows flagged partial in `verification_notes`. Both deliverables were re-read after writing. Nothing was run-tested; no performance claim in this report is benchmarked.
