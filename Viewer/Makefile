# Make Viewer
BUILD   = build
INCLUDE = viewer.h
SRC     = about.c alert.c app.c document.c main.c resource.c
OBJ     = $(addprefix $(BUILD)/, $(SRC:.c=.o))
OUT     = a.out
UI      = help-overlay.ui menus.ui
ASSETS  = $(addprefix gtk/, $(UI))
.PHONY: all clean
all: $(OUT)
clean:
	@$(RM) $(OUT)
	@$(RM) $(BUILD)/*.o
	@$(RM) resource.c
$(OUT): $(OBJ)
	@$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBS)
$(OBJ): $(BUILD)/%.o: %.c $(INCLUDE)
	@mkdir -p $(BUILD)
	@$(CC) $(CFLAGS) -o $@ -c $<
resource.c: resource.xml $(ASSETS)
	@$(CR) $@ $<
