NAME		= libft.a

CC			= gcc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs

LIBFT_SRCS	= libft/ft_strlen.c \
			  libft/ft_strdup.c \
			  libft/ft_strjoin.c \
			  libft/ft_strncmp.c \
			  libft/ft_strcmp.c \
			  libft/ft_bzero.c \
			  libft/ft_memcpy.c \
			  libft/ft_itoa.c \
			  libft/ft_putchar_fd.c \
			  libft/ft_putstr_fd.c \
			  libft/ft_putendl_fd.c \
			  libft/ft_lstnew.c \
			  libft/ft_lstadd_back.c \
			  libft/ft_lstlast.c \
			  libft/ft_lstsize.c

PRINTF_SRCS	= printf/ft_printf.c \
			  printf/tools.c \
			  printf/tools2.c \
			  printf/printf_tools.c \
			  printf/printf_tools2.c

MALLOC_SRCS	= libmalloc/ft_malloc.c \
			  libmalloc/ft_free.c \
			  libmalloc/ft_realloc.c \
			  libmalloc/utils.c

SRCS		= $(LIBFT_SRCS) $(PRINTF_SRCS) $(MALLOC_SRCS)
OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -I . -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
