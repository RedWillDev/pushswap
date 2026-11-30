NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -I.
RM = rm -f

SRC = main.c \
	cleanup.c \
	srcs/piles/push.c \
	srcs/piles/swap.c \
	srcs/piles/reverse_rotate.c \
	srcs/piles/rotate.c \
	srcs/algos/o2n.c \
	srcs/algos/radixsort.c \
	srcs/algos/medium/medium.c \
	srcs/algos/medium/chunking.c \
	srcs/algos/adaptive.c \
	srcs/bench/count.c \
	srcs/bench/bench.c \
	srcs/parsing/parsing.c \
	srcs/parsing/process_args.c \
	srcs/parsing/strategy.c

OBJ = $(SRC:.c=.o)
LIBFT = libft/libft.a

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

$(LIBFT): $(wildcard libft/*.c) libft/Makefile libft/libft.h
	$(MAKE) -C libft

%.o: %.c push_swap.h libft/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)
	$(MAKE) -C libft clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C libft fclean

re: fclean all


.PHONY: all clean fclean re
