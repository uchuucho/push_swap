NAME = push_swap
CHECKER = checker
CC = cc
CFLAGS = -Wall -Wextra -g -MMD -MP
RM = rm -f

LIBFT_DIR = libft
PRINTF_DIR = ft_printf
GNL_DIR = get_next_line
LIBFT = $(LIBFT_DIR)/libft.a
PRINTF = $(PRINTF_DIR)/libftprintf.a
SRCS = error_handling.c \
		main.c ops_push.c \
		ops_rotate.c ops_rrotate.c ops_swap.c \
		ranks.c \
		run_algorithms.c \
		sort_complex.c sort_medium.c sort_simple.c sort_small.c \
		sort_medium_cost.c sort_medium_moves.c \
		stack_init.c stack_utils.c \
		strategy_selection.c \
		validate_utils.c validate.c
OBJS = $(SRCS:.c=.o)
DEPS = $(SRCS:.c=.d)

CHECKER_SRCS = checker_bonus.c \
		error_handling.c ranks.c \
		stack_init.c stack_utils.c \
		validate_utils.c validate.c \
		ops_push.c ops_rotate.c ops_rrotate.c ops_swap.c \
		$(GNL_DIR)/get_next_line.c $(GNL_DIR)/get_next_line_utils.c
CHECKER_OBJS = $(CHECKER_SRCS:.c=.o)
CHECKER_DEPS = $(CHECKER_SRCS:.c=.d)

all : $(LIBFT) $(PRINTF) $(NAME)
bonus : $(LIBFT) $(PRINTF) $(CHECKER)

$(LIBFT) :
	$(MAKE) -C $(LIBFT_DIR)

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft -L$(PRINTF_DIR) -lftprintf -o $(NAME)

$(CHECKER): $(CHECKER_OBJS)
	$(CC) $(CFLAGS) $(CHECKER_OBJS) -L$(LIBFT_DIR) -lft -L$(PRINTF_DIR) -lftprintf -o $(CHECKER)

%.o : %.c
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(GNL_DIR) -c $< -o $@

clean :
	$(RM) $(OBJS) $(DEPS) $(CHECKER_OBJS) $(CHECKER_DEPS)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(PRINTF_DIR) clean

fclean : clean
	$(RM) $(NAME) $(CHECKER)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(PRINTF_DIR) fclean

re : fclean all

.PHONY: all bonus clean fclean re
-include $(DEPS) $(CHECKER_DEPS)
