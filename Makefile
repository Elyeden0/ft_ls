NAME		= ft_ls

CC			= gcc
CFLAGS		= -Wall -Wextra -Werror

SRCS_DIR	= srcs
LIBFT_DIR	= libft
BONUS_DIR	= bonus
INCLUDES	= -I includes -I $(LIBFT_DIR)

SRCS		= $(SRCS_DIR)/main.c \
			  $(SRCS_DIR)/parse_args.c \
			  $(SRCS_DIR)/collect.c \
			  $(SRCS_DIR)/sort.c \
			  $(SRCS_DIR)/display.c \
			  $(SRCS_DIR)/display_long.c \
			  $(SRCS_DIR)/format.c \
			  $(SRCS_DIR)/permissions.c \
			  $(SRCS_DIR)/time_format.c \
			  $(SRCS_DIR)/utils.c \
			  $(SRCS_DIR)/entry.c

OBJS		= $(SRCS:.c=.o)

SHARED_SRCS	= $(SRCS_DIR)/display_long.c \
			  $(SRCS_DIR)/format.c \
			  $(SRCS_DIR)/permissions.c \
			  $(SRCS_DIR)/time_format.c \
			  $(SRCS_DIR)/utils.c \
			  $(SRCS_DIR)/entry.c

BONUS_ONLY	= $(BONUS_DIR)/main_bonus.c \
			  $(BONUS_DIR)/parse_args_bonus.c \
			  $(BONUS_DIR)/collect_bonus.c \
			  $(BONUS_DIR)/sort_bonus.c \
			  $(BONUS_DIR)/display_bonus.c

BONUS_SRCS	= $(BONUS_ONLY) $(SHARED_SRCS)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

LIBFT		= $(LIBFT_DIR)/libft.a

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft -o $(NAME)

$(LIBFT):
	@$(MAKE) -s -C $(LIBFT_DIR)

$(SRCS_DIR)/%.o: $(SRCS_DIR)/%.c
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BONUS_DIR)/%.o: $(BONUS_DIR)/%.c
	@$(CC) $(CFLAGS) $(INCLUDES) -I $(BONUS_DIR) -c $< -o $@

bonus: fclean $(LIBFT) $(BONUS_OBJS)
	@$(CC) $(CFLAGS) $(BONUS_OBJS) -L$(LIBFT_DIR) -lft -o $(NAME)

clean:
	@$(MAKE) -s -C $(LIBFT_DIR) clean
	@rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	@$(MAKE) -s -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)

re: fclean all

rebonus: fclean bonus

.PHONY: all clean fclean re bonus rebonus
