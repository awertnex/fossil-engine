-include ../../Makefile.prefix

SRC = main.c

OBJ = $(patsubst %.c,$(DIR_OBJ)/%.o,$(SRC))

all: link package

$(DIR_OBJ)/%.o: $(DIR_SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEP_CFLAGS) -MF $(@:.o=.d) -c $< -o $@

-include $(OBJ:.o=.d)

link: $(OBJ)
	@mkdir -p $(DIR_OUT)
	$(CC) $(LDFLAGS) $(DEP_LDFLAGS) $^ -o $(DIR_OUT)/ui $(LDLIBS) $(DEP_LDLIBS)

package: link
	@cp -pr	../../$(FSL_NAME)/$(FSL_NAME)/* $(DIR_OUT)/
	@cp -pr	assets/ $(DIR_OUT)/
