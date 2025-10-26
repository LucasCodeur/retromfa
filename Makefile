.SILENT:

include config.mk
include retromfa.mk

OBJS 			:= $(patsubst $(SRCSDIR)%.c, $(OBJS_DIR)%.o, $(SRCS))
DEPS 			:= $(OBJS:.o=.d)
TEST_OBJS   	:= $(filter-out $(OBJS_DIR)srcs/main.o, $(OBJS))

all: $(NAME)
.PHONY: all

$(NAME): $(LIBFT_NAME) $(LIBMLX_NAME) Makefile $(OBJS) | $(EXEC_DIR)
	echo "$(PURPLE)Compiling $(NAME) in progress...$(RESET)"
	$(CC) $(CFLAGS) $(CCFLAGS) -o $(EXEC) $(OBJS) $(LIBFT_PATH) $(LIBMLX_PATH) -lXext -lX11 -lm $(LDFLAGS)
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

$(LIBFT_NAME): FORCE
	$(MAKE) -sC $(LIBFT_DIR)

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

$(UNIT_TEST_EXEC): all $(OBJS) $(UNIT_TEST_SRC) | $(EXEC_DIR)
	echo "$(PURPLE)Compiling unit tests...$(RESET)"
	$(CC) $(CFLAGS) $(CCFLAGS) -o $@ $(TEST_OBJS) $(UNIT_TEST_SRC) $(LDFLAGS)
	echo "$(GREEN)Unit tests compiled successfully!$(RESET)"
.PHONY: $(UNIT_TEST_EXEC)

clean:
	$(RM_DIR) $(OBJS_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(LIBMLX_DIR) clean
	echo "$(RED)Cleaning of .o and .d files completed successfully! ／人◕ ‿‿ ◕人＼$(RESET)"
.PHONY: clean

fclean: clean
	$(RM_DIR) $(EXEC_DIR)
	$(MAKE) -C $(LIBFT_DIR) fclean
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

launch: all
	echo "$(PURPLE)────────────────────────────────────────────$(RESET)"
	echo "$(PURPLE)🚀 Launching $(NAME) with args: $(BOLD_UNDERLINE)$(ARGS)$(RESET)"
	echo "$(PURPLE)────────────────────────────────────────────$(RESET)"
	./$(EXEC) $(ARGS)
	echo "$(GREEN)────────────────────────────────────────────$(RESET)"
	echo "$(GREEN)✅ Execution of $(NAME) finished! ✨$(RESET)"
	echo "$(GREEN)────────────────────────────────────────────$(RESET)"
.PHONY: launch

unit_test: $(OBJS_DIR) $(UNIT_TEST_EXEC)
	echo "$(GREEN)Running unit tests...$(RESET)"
	./$(UNIT_TEST_EXEC)
	$(RM) $(UNIT_TEST_EXEC)
.PHONY: unit_test

re: fclean all
.PHONY: re

FORCE:

-include $(DEPS)