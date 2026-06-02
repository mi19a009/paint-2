# Make
BUILD   = build
GTK     = pkg-config gtk+-3.0
CFLAGS  = -Wall -Wextra $(shell $(GTK) --cflags)
CDEBUG  = -g
CNDEBUG = -O2 -DNDEBUG -DG_DISABLE_ASSERT -DG_DISABLE_CAST_CHECKS
LIBS    = -lm $(shell $(GTK) --libs)
CR      = glib-compile-resources --generate-source --target
LINGUAS = ja
MSGFMT  = $(addprefix $(BUILD)/, $(addsuffix /$(MSGOBJ), $(LINGUAS)))
MSGOBJ  = LC_MESSAGES/paint.mo
export BUILD CFLAGS LIBS CR
.PHONY: all build clean debug msgfmt release viewer
all: msgfmt build
build: viewer
msgfmt: $(MSGFMT)
clean:
	@$(RM) */*/$(MSGOBJ)
	@$(MAKE) build TARGET=clean
	@$(MAKE) build TARGET=clean BUILD=debug
	@$(MAKE) build TARGET=clean BUILD=release
debug:
	@$(MAKE) BUILD=debug "CFLAGS = $(CFLAGS) $(CDEBUG)"
release:
	@$(MAKE) BUILD=release "CFLAGS = $(CFLAGS) $(CNDEBUG)"
viewer:
	@mkdir -p $(BUILD)
	@cd Viewer && $(MAKE) $(TARGET) OUT=../$(BUILD)/viewer
$(MSGFMT): $(BUILD)/%/$(MSGOBJ): msg/%.po
	@mkdir -p $(dir $@)
	@msgfmt -o $@ $<
