NAME1				= server
NAME2				= client
NAME1_SRC			= server.c
NAME2_SRC			= client.c
OBJS_NAME1			= $(NAME1_SRC:.c=.o)
OBJS_NAME2			= $(NAME2_SRC:.c=.o)

CC = cc
CFLAGS = -g -Wall -Wextra -Werror

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

INCLUDES = -Iincludes -Ilibft

all: $(LIBFT) $(NAME1) $(NAME2)

$(LIBFT):
	$(MAKE) -sC $(LIBFT_DIR)


$(NAME1): $(OBJS_NAME1)
		$(CC) $(CFLAGS) $(INCLUDES) $(OBJS_NAME1) $(LIBFT) -o $(NAME1)

$(NAME2): $(OBJS_NAME2)
		$(CC) $(CFLAGS) $(INCLUDES) $(OBJS_NAME2) $(LIBFT) -o $(NAME2)

clean:
	rm -rf $(OBJS_NAME1) $(OBJS_NAME2)
	$(MAKE) -sC $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(NAME1) $(NAME2)
	rm -rf $(OBJS_NAME1) $(OBJS_NAME2)
	$(MAKE) -sC $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re