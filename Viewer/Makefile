# Make Viewer
APP      = mi19a009-viewer
APPID    = com.github.mi19a009.PictureViewer
LINGUAS  = ja
OBJ      = $(SRC:%.c=$(OBJDIR)/%.o)
OBJDIR   = release
OUT      = $(OUTDIR)/bin/$(APP)
OUTCONF  = $(OUTDIR)/share/glib-2.0/schemas/$(APPID).gschema.xml
OUTDIR   = $(HOME)/.local
OUTENTRY = $(OUTDIR)/share/applications/$(APPID).desktop
OUTICON  = $(OUTDIR)/share/icons/hicolor/scalable/apps/$(APPID).svg
OUTLANG  = $(LINGUAS:%=$(OUTDIR)/share/locale/%/LC_MESSAGES/$(APP).mo)
SCHEMAS  = glib-compile-schemas $(dir $(OUTCONF))
SRC      = about.c alert.c app.c document.c main.c viewer.gresource.c
SRCICON  = icons/scalable/actions/viewer.svg
SRCUI    = gtk/help-overlay.ui gtk/menus.ui
override CFLAGS += $(shell pkg-config gtk+-3.0 --cflags)
override LIBS   += $(shell pkg-config gtk+-3.0 --libs) -lm
.PHONY: build clean clean-obj clean-out clean-tmp debug release
release: $(OUT) $(OUTCONF) $(OUTENTRY) $(OUTICON) $(OUTLANG)
clean: clean-out clean-tmp
	@$(MAKE) clean-obj
	@$(MAKE) clean-obj OBJDIR=build
	@$(MAKE) clean-obj OBJDIR=debug
clean-obj:
	$(RM) $(OBJ)
clean-out:
	$(RM) $(OUT)
	$(RM) $(OUTCONF)
	$(RM) $(OUTENTRY)
	$(RM) $(OUTICON)
	$(RM) $(OUTLANG)
	$(SCHEMAS)
clean-tmp:
	$(RM) viewer.gresource.c
	$(RM) viewer.gschema.valid
build:
	@$(MAKE) OBJDIR=build
debug:
	@$(MAKE) OBJDIR=debug
viewer.gresource.c: viewer.gresource.xml $(SRCICON) $(SRCUI)
	@echo $@
	@glib-compile-resources --generate-source --target $@ $<
viewer.gschema.valid: viewer.gschema.xml
	@echo $@
	@glib-compile-schemas --dry-run --strict --schema-file=$<
	@touch $@
$(OBJ): $(OBJDIR)/%.o: %.c viewer.h
	@echo $@
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -o $@ -c $<
$(OUT): $(OBJ)
	@echo $@
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBS)
$(OUTCONF): viewer.gschema.xml viewer.gschema.valid
	@echo $@
	@mkdir -p $(dir $@)
	@cp $< $@
	@$(SCHEMAS)
$(OUTENTRY): viewer.desktop
	@echo $@
	@mkdir -p $(dir $@)
	@cp $< $@
$(OUTICON): $(SRCICON)
	@echo $@
	@mkdir -p $(dir $@)
	@cp $< $@
$(OUTLANG): $(OUTDIR)/share/locale/%/LC_MESSAGES/$(APP).mo: locale/%.po
	@echo $@
	@mkdir -p $(dir $@)
	@msgfmt -o $@ $<
