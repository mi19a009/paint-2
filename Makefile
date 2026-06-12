# Make
CFLAGS   = $(DBUILD) $(DRELEASE)
DBUILD   = -Wall -fanalyzer
DDEBUG   = -O0 -g
DRELEASE = -O2 -march=native -mtune=native -DNDEBUG -DG_DISABLE_ASSERT -DG_DISABLE_CAST_CHECKS
TARGET   = release
export CC CFLAGS LIBS
.PHONY: build clean debug release Viewer
release: Viewer
clean:
	@$(MAKE) TARGET=$@
build:
	@$(MAKE) TARGET=$@ "CFLAGS = $(DBUILD)"
debug:
	@$(MAKE) TARGET=$@ "CFLAGS = $(DBUILD) $(DDEBUG)"
Viewer:
	@cd $@ && $(MAKE) $(TARGET)
