override SRCS_DIR        := srcs/
override SRCS             = $(addprefix $(SRCS_DIR), $(SRC))

override EXTRACT_DIR        := extract/
override MLX_DIR		    := mlx/

SRC += $(addprefix $(MAIN_DIR), $(addsuffix .c, $(MAIN)))

override MAIN := \
        main \

SRC += $(addprefix $(EXTRACT_DIR), $(addsuffix .c, $(EXTRACT_SRC)))

override EXTRACT_SRC := \
	extract \
    guess_dims \
	find_and_read \
	read_sign \

SRC += $(addprefix $(MLX_DIR), $(addsuffix .c, $(MLX_SRC)))

override MLX_SRC := \
	draw \
	hook \
	init \

