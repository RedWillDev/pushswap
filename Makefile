NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

SRC = chunking.c cleanup.c o2n.c parsing.c strategy.c push.c \
	reverse_rotate.c rotate.c swap.c radixsort.c main.c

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
