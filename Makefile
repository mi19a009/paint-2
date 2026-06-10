# Make
BUILD   = -Wall -fanalyzer `pkg-config gtk+-3.0 --cflags`
DEBUG   = -O0 -g
RELEASE = -O2 -march=native -mtune=native -DNDEBUG -DG_DISABLE_ASSERT -DG_DISABLE_CAST_CHECKS
CFLAGS  = $(BUILD) $(RELEASE)
LIBS    = -lm `pkg-config gtk+-3.0 --libs`
OBJDIR  = release
TARGET  = install
export CC CFLAGS LIBS
.PHONY: all build clean debug install release uninstall Viewer
all: Viewer
install: all
settings uninstall:
	@$(MAKE) TARGET=$@
clean:
	@$(MAKE) TARGET=$@ OBJDIR=build
	@$(MAKE) TARGET=$@ OBJDIR=debug
	@$(MAKE) TARGET=$@ OBJDIR=release
build:
	@$(MAKE) TARGET=build OBJDIR=build "CFLAGS = $(BUILD)"
debug:
	@$(MAKE) TARGET=build OBJDIR=debug "CFLAGS = $(BUILD) $(DEBUG)"
release:
	@$(MAKE) TARGET=build OBJDIR=release "CFLAGS = $(BUILD) $(RELEASE)"
Viewer:
	@cd $@ && $(MAKE) $(TARGET) OBJDIR=$(OBJDIR)
