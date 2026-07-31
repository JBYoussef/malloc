NAME = ft_malloc
CC = cc
CFLAGS = -Wall -Wextra -Werror -Ilibft
OBJS = malloc.o free.o realloc.o
HEADERS = ft_malloc.h
LIBFT = libft/libft.a

ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif

all: $(NAME)

$(OBJS): $(HEADERS)

$(LIBFT):
	$(MAKE) -C libft

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

clean:
	rm -rf $(OBJS)
	$(MAKE) -C libft clean

fclean: clean
	rm -rf $(NAME)
	$(MAKE) -C libft fclean

re: fclean all
