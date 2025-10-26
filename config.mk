NAME            := retromfa
EXEC            := exec/$(NAME)
OBJS_DIR        := .objs/
EXEC_DIR        := exec/
INCLUDE_DIR		:= includes/

LIBFT_DIR       = libft/
LIBFT_TARGET    = ../libft/libft.a
LIBMLX_DIR      = .minilibx-linux/
LIBFT_NAME      = libft.a
LIBMLX_NAME     = libmlx.a
LIBFT_PATH      = $(LIBFT_DIR)$(LIBFT_NAME)
LIBMLX_PATH     = $(LIBMLX_DIR)$(LIBMLX_NAME)


CC              := cc
MAKE            := make
RM              := rm -f
RM_DIR          := rm -rf

CFLAGS          := -Wall -Wextra -Werror -g3
CCFLAGS			:= -MMD -MP -I $(INCLUDE_DIR)
LDFLAGS			:= -lm

INC             := -I.$(INCLUDE_DIR)

PURPLE          := \033[1;35m
GREEN           := \033[1;32m
RED             := \033[1;31m
YELLOW          := \033[33m
BOLD_UNDERLINE  := \033[1;4m
RESET           := \033[0m