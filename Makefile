LUA ?= lua
TIMING ?= 1
export TIMING

# The timer needs Lua 5.5 with the bit and ffi modules that tam-moon installs.
# Without them, or with "make MAKE_TIMER=", the same stages run without
# progress lines, times, stall checks or the block on sudo and pkexec in tests.
ifneq ($(origin MAKE_TIMER),command line)
MAKE_TIMER  := $(LUA) $(CURDIR)/tools/make-timer.lua
ifneq ($(shell TAM_MAKE_STAGE_WAIT_FILE= $(MAKE_TIMER) wait true >/dev/null 2>&1 && echo yes),yes)
MAKE_TIMER  :=
ifeq ($(MAKELEVEL),0)
$(warning no timing, stall checks or root block: $(LUA) cannot load bit and ffi; install tam-moon)
endif
endif
endif
RUN_SESSION  = $(if $(MAKE_TIMER),$(MAKE_TIMER) session,sh -c 'shift; exec "$$@"' _)
RUN_STAGE    = $(if $(MAKE_TIMER),$(MAKE_TIMER) run,sh -c 'shift; exec "$$@"' _)
RUN_EACH     = $(if $(MAKE_TIMER),$(MAKE_TIMER) each,sh -c 'shift; for c; do sh -c "$$c" || exit 1; done' _)
# Build stages use every CPU, or share the jobs of an outer "make -j".
JOBS        ?= $(shell nproc)
PAR          = $(if $(findstring jobserver,$(MAKEFLAGS)),,-j$(JOBS))

PREFIX ?= $(HOME)/.local
BINDIR ?= $(PREFIX)/bin
LIBTAM_PREFIX ?= $(HOME)/.local
BUILD ?= build
VERSION := $(shell cat VERSION)

# libtam 0.15.0 and later set no feature macros; GNU keeps the C library
# functions tam-view was built with (C23 strtoul) in every file.
CPPFLAGS += -D_GNU_SOURCE -D_POSIX_C_SOURCE=200809L -D_XOPEN_SOURCE=700 \
            -D_FILE_OFFSET_BITS=64 -Iinclude -I$(LIBTAM_PREFIX)/include
CFLAGS ?= -O2 -g
override CFLAGS += -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wvla
# The document source, layout and renderers are libtam-render (libtam 0.13.0),
# linked before libtam.
LIBTAM ?= $(addprefix $(LIBTAM_PREFIX)/lib/,libtam-render.a libtam-tui.a libtam-actions.a libtam-keymap.a libtam.a)
OBJECTS = $(addprefix $(BUILD)/,main.o watch.o core.o pager.o interface.o doc.o)

all:
	+@$(RUN_SESSION) "tam-view: all" $(MAKE) --no-print-directory _all

_all:
	+@$(RUN_STAGE) "Build tam-view" $(MAKE) $(PAR) --no-print-directory $(BUILD)/tam-view

libtam-check:
	@printf '#include <tam.h>\n#if TAM_VERSION_MAJOR == 0 && TAM_VERSION_MINOR < 50\n#error libtam 0.50.0 or later required\n#endif\n#include <tam_render.h>\n#include <tam_tui.h>\n' | $(CC) $(CPPFLAGS) -x c -fsyntax-only - || { echo 'tam-view requires libtam 0.50.0 or later, with libtam-render' >&2; exit 1; }

$(OBJECTS): | libtam-check

$(BUILD)/tam-view: $(OBJECTS) $(LIBTAM)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS) $(LIBTAM)

$(BUILD)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c -o $@ $<

$(BUILD)/main.o $(BUILD)/pager.o: CPPFLAGS += -DVIEW_VERSION='"$(VERSION)"'
$(BUILD)/main.o $(BUILD)/pager.o: VERSION

# The same viewer, looking at a watched file every 60 ms (more than the 50 ms
# it gives a lone Esc).
$(BUILD)/quick/tam-view: $(OBJECTS) src/pager.c $(LIBTAM) Makefile
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -DVIEW_VERSION='"$(VERSION)"' -DWATCH_INTERVAL_MS=60 $(CFLAGS) $(LDFLAGS) -o $@ src/pager.c $(filter-out $(BUILD)/pager.o,$(OBJECTS)) $(LIBTAM)

$(BUILD)/test-pty: CPPFLAGS += -DVIEW_VERSION='"$(VERSION)"'
$(BUILD)/test-pty: tests/test-pty.c tests/pty-harness.h tests/pty-settle.h VERSION | libtam-check
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $<

$(BUILD)/test-keys: CPPFLAGS += -DVIEW_VERSION='"$(VERSION)"'
$(BUILD)/test-keys: tests/test-keys.c tests/pty-harness.h tests/pty-settle.h VERSION | libtam-check
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $<

# The core must need neither front end, so it links without their libraries.
$(BUILD)/test-core: tests/test-core.c $(addprefix $(BUILD)/,core.o watch.o doc.o) $(LIBTAM)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(addprefix $(BUILD)/,core.o watch.o doc.o) $(addprefix $(LIBTAM_PREFIX)/lib/,libtam-render.a libtam.a)

# The renderer's own tests are in libtam (tests/test_render*.c).
test:
	+@$(RUN_SESSION) "tam-view: test" $(MAKE) --no-print-directory _test

_test:
	+@$(RUN_STAGE) "Build test suite" $(MAKE) $(PAR) --no-print-directory $(BUILD)/tam-view $(BUILD)/quick/tam-view $(BUILD)/test-core $(BUILD)/test-pty $(BUILD)/test-keys
	@$(RUN_STAGE) "Core tests" $(BUILD)/test-core
	@$(RUN_STAGE) "PTY tests" env LUA="$(LUA)" $(BUILD)/test-pty $(BUILD)/quick/tam-view
	@$(RUN_STAGE) "Key tests" $(BUILD)/test-keys $(BUILD)/quick/tam-view
	@$(RUN_STAGE) "CLI tests" env LUA="$(LUA)" sh tests/cli.sh $(BUILD)/tam-view $(VERSION)

sanitize:
	+@$(RUN_SESSION) "tam-view: sanitize" $(MAKE) --no-print-directory _sanitize

_sanitize:
	+$(MAKE) --no-print-directory BUILD=$(BUILD)/sanitize \
	  CFLAGS='-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-pie' \
	  LDFLAGS='-fsanitize=address,undefined -no-pie' _test

# Break the viewer once for each entry in tests/keys.lua, in a temporary copy,
# and check that its test notices. ONLY=<id> proves one entry.
prove:
	+@$(RUN_SESSION) "tam-view: prove" $(MAKE) --no-print-directory _prove

_prove:
	+@$(RUN_STAGE) "Build test suite" $(MAKE) $(PAR) --no-print-directory $(BUILD)/quick/tam-view $(BUILD)/test-pty $(BUILD)/test-keys
	@$(RUN_STAGE) "Prove the tests" env BUILD='$(BUILD)' CC='$(CC)' CPPFLAGS='$(CPPFLAGS)' LIBS='$(LIBTAM)' VERSION='$(VERSION)' LUA='$(LUA)' $(LUA) tools/prove.lua $(ONLY)

# The gate for a P06 slice: make check-slice SLICE=VT01
check-slice:
	@$(LUA) tools/check-slice.lua $(SLICE)

install:
	+@$(RUN_SESSION) "tam-view: install" $(MAKE) --no-print-directory _install

_install:
	+@$(RUN_STAGE) "Build tam-view" $(MAKE) $(PAR) --no-print-directory $(BUILD)/tam-view
	@$(RUN_STAGE) "Install tam-view" install -Dm755 $(BUILD)/tam-view $(DESTDIR)$(BINDIR)/tam-view

uninstall:
	+@$(RUN_SESSION) "tam-view: uninstall" $(MAKE) --no-print-directory _uninstall

_uninstall:
	@$(RUN_STAGE) "Uninstall tam-view" rm -f $(DESTDIR)$(BINDIR)/tam-view

clean:
	+@$(RUN_SESSION) "tam-view: clean" $(MAKE) --no-print-directory _clean

_clean:
	@$(RUN_STAGE) "Remove build output" rm -rf build

.PHONY: all _all test _test prove _prove check-slice sanitize _sanitize install _install uninstall _uninstall clean _clean libtam-check

-include $(OBJECTS:.o=.d)
