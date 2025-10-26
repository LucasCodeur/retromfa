.SILENT:

include config.mk
include retromfa.mk

OBJS 			:= $(patsubst $(SRCSDIR)%.c, $(OBJS_DIR)%.o, $(SRCS))
DEPS 			:= $(OBJS:.o=.d)
TEST_OBJS   	:= $(filter-out $(OBJS_DIR)srcs/main.o, $(OBJS))

all: $(NAME)
.PHONY: all

$(NAME): $(LIBMLX_NAME) Makefile $(OBJS) | $(EXEC_DIR)
	echo "$(PURPLE)Compiling $(NAME) in progress...$(RESET)"
	$(CC) $(CFLAGS) $(CCFLAGS) -o $(EXEC) $(OBJS) $(LIBMLX_PATH) -lXext -lX11 -lm $(LDFLAGS)
	echo "$(GREEN)$(EXEC) completed successfully!$(RESET)"

	echo "$(GREEN)"
	echo "┌───────────────────────────────────────────────────────────┐"
	echo "│      Compilation finished successfully! ᕕ(⌐■_■)ᕗ ♪♬       │"
	echo "└───────────────────────────────────────────────────────────┘"
	echo "                      ☆  *    .      ☆"
	echo "                        ∧＿∧   ∩    * ☆"
	echo "                 *  ☆ ( ・∀・)/ ."
	echo "                  .  ⊂      ノ* ☆"
	echo "                ☆ * (つ   ノ  .☆"
	echo "                      (ノ"
	echo "$(RESET)"
.PHONY: $(NAME)

$(LIBMLX_NAME): FORCE
	$(MAKE) -sC $(LIBMLX_DIR)

$(OBJS_DIR)%.o: $(SRCSDIR)%.c | $(OBJS_DIR)
	mkdir -p $(dir $@)
	echo "$(PURPLE)Compiling $<...$(RESET)"
	$(CC) $(CFLAGS) $(CCFLAGS) -c -o $@ $<
	echo "$(GREEN)$< compiled successfully!$(RESET)"

$(OBJS_DIR):
	echo "$(YELLOW)Creating directory $(OBJS_DIR)...$(RESET)"
	mkdir -p $(OBJS_DIR)
.PHONY: $(OBJS_DIR)

$(EXEC_DIR):
	echo "$(YELLOW)Creating directory $(EXEC_DIR)...$(RESET)"
	mkdir -p $(EXEC_DIR)
.PHONY: $(EXEC_DIR)

clean:
	$(RM_DIR) $(OBJS_DIR)
	$(MAKE) -C $(LIBMLX_DIR) clean
	echo "$(RED)Cleaning of .o and .d files completed successfully! ／人◕ ‿‿ ◕人＼$(RESET)"
.PHONY: clean

fclean: clean
	$(RM_DIR) $(EXEC_DIR)
	echo "$(RED)"
	echo "┌──────────────────────────────────────────────────────────┐"
	echo "│      Deletion finished successfully! ( ◔ ω ◔) ノシ       │"
	echo "└──────────────────────────────────────────────────────────┘"
	echo "                           ╱|、"
	echo "                         (˚ˎ 。7"
	echo "                          |、˜|"
	echo "                         じしˍ,)ノ"
	echo "$(RESET)"
.PHONY: fclean

re: fclean all
.PHONY: re

FORCE:

-include $(DEPS)