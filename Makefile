NAME := ft_nm
CC := cc
CFLAGS := -Wall -Wextra -Werror
CPPFLAGS := -Iinclude -Ilibft/include -Ilibft

LIBFT_DIR := libft
LIBFT_A := $(LIBFT_DIR)/libft.a

SRC := \
	src/main.c \
	src/core/nm.c \
	src/elf/memory_map.c \
	src/elf/elf_ident.c \
	src/io/putstr_fd.c \
	src/io/puthex.c \
	src/utils/error.c

OBJ := $(SRC:.c=.o)

GREEN := \033[0;32m
BLUE := \033[0;34m
YELLOW := \033[0;33m
RESET := \033[0m

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT_A)
	@printf "$(BLUE)[LINK]$(RESET) $(NAME)\n"
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT_A) -o $(NAME)
	@printf "$(GREEN)[OK]$(RESET) built $(NAME)\n"

$(LIBFT_A):
	@printf "$(BLUE)[SUBMODULE]$(RESET) updating $(LIBFT_DIR)\n"
	@git submodule update --init --recursive
	@if [ ! -f "$(LIBFT_DIR)/Makefile" ]; then \
		printf "$(YELLOW)[ERROR]$(RESET) $(LIBFT_DIR)/Makefile not found after submodule update\n"; \
		exit 1; \
	fi
	@printf "$(BLUE)[BUILD]$(RESET) $(LIBFT_DIR)\n"
	@$(MAKE) -C $(LIBFT_DIR)

%.o: %.c
	@printf "$(BLUE)[CC]$(RESET) $<\n"
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	@printf "$(BLUE)[CLEAN]$(RESET) objects\n"
	@rm -f $(OBJ)
	@if [ -f "$(LIBFT_DIR)/Makefile" ]; then \
		printf "$(BLUE)[CLEAN]$(RESET) $(LIBFT_DIR)\n"; \
		$(MAKE) -C $(LIBFT_DIR) clean; \
	fi

fclean: clean
	@printf "$(BLUE)[FCLEAN]$(RESET) $(NAME)\n"
	@rm -f $(NAME)
	@if [ -f "$(LIBFT_DIR)/Makefile" ]; then \
		printf "$(BLUE)[FCLEAN]$(RESET) $(LIBFT_DIR)\n"; \
		$(MAKE) -C $(LIBFT_DIR) fclean; \
	fi

re: fclean all

submodule:
	@printf "$(BLUE)[SUBMODULE]$(RESET) updating $(LIBFT_DIR)\n"
	@git submodule update --init --recursive

.PHONY: all clean fclean re submodule
