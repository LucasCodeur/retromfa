override SRCS_DIR        := srcs/
override SRCS             = $(addprefix $(SRCS_DIR), $(SRC))

SRC += $(addprefix $(MAIN_DIR), $(addsuffix .c, $(MAIN)))

override MAIN := \
        main \
