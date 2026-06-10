# Make Viewer
OUTNAME  = viewer
BINNAME  = mi19a009-viewer
LONGNAME = com.github.mi19a009.PictureViewer
LINGUAS  = ja
OBJDIR   = obj
OUT      = ../$(OBJDIR)/$(OUTNAME)
OBJ      = $(SRC:%.c=$(OBJDIR)/%.o)
SRC      = about.c alert.c app.c document.c main.c viewer.gresource.c
TEMP     = viewer.gresource.c viewer.gschema.valid $(OBJ) $(OUT)
ICON     = icons/scalable/actions/viewer.svg
UI       = gtk/help-overlay.ui gtk/menus.ui
INST     = $(HOME)/.local
INSTALL  = $(INSTBIN) $(INSTDESK) $(INSTCONF) $(INSTICON) $(INSTLANG)
INSTBIN  = $(INST)/bin/$(BINNAME)
INSTCONF = $(INST)/share/glib-2.0/schemas/$(LONGNAME).gschema.xml
INSTDESK = $(INST)/share/applications/$(LONGNAME).desktop
INSTICON = $(INST)/share/icons/hicolor/scalable/apps/$(LONGNAME).svg
INSTLANG = $(LINGUAS:%=$(INST)/share/locale/%/LC_MESSAGES/$(BINNAME).mo)
.PHONY: all build clean install settings uninstall
all: install
build: $(OUT)
install: $(INSTALL)
settings: $(INSTCONF)
clean:
	$(RM) $(TEMP)
uninstall:
	$(RM) $(INSTALL)
$(OUT): $(OBJ)
	@echo $@
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBS)
$(OBJ): $(OBJDIR)/%.o: %.c viewer.h
	@echo $@
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -o $@ -c $<
viewer.gresource.c: viewer.gresource.xml $(ICON) $(UI)
	@echo $@
	@glib-compile-resources --generate-source --target $@ $<
viewer.gschema.valid: viewer.gschema.xml
	@echo $@
	@glib-compile-schemas --dry-run --strict --schema-file=$<
	@touch $@
$(INSTBIN): $(OUT)
	@echo $@
	@mkdir -p $(dir $@)
	@cp $< $@
$(INSTCONF): viewer.gschema.xml viewer.gschema.valid
	@echo $@
	@mkdir -p $(dir $@)
	@cp $< $@
	@glib-compile-schemas $(dir $@)
$(INSTDESK): viewer.desktop
	@echo $@
	@mkdir -p $(dir $@)
	@sed -e "s#BINNAME#$(BINNAME)#" $< > $@
$(INSTICON): $(ICON)
	@echo $@
	@mkdir -p $(dir $@)
	@cp $< $@
$(INSTLANG): $(INST)/share/locale/%/LC_MESSAGES/$(BINNAME).mo: locale/%.po
	@echo $@
	@mkdir -p $(dir $@)
	@msgfmt -o $@ $<
