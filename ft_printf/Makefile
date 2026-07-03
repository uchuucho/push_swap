NAME = libftprintf.a
HEADER = ft_printf.h
CC = cc
CFLAGS = -Wall -Wextra -Werror -g -MMD -MP
LIB = ar rcs
RM = rm -f
SRCS =  ft_printf.c \
		ft_print_char.c \
		ft_print_str.c \
		ft_print_int.c \
		ft_print_uint.c \
		ft_print_hex.c \
		ft_print_ptr.c
OBJS = $(SRCS:.c=.o)
DEPS = $(SRCS:.c=.d)
all : $(NAME)
$(NAME): $(OBJS)
	$(LIB) $(NAME) $(OBJS)
%.o : %.c $(HEADER)
	$(CC) $(CFLAGS) -I. -c $< -o $@
clean :
	$(RM) $(OBJS) $(DEPS)
fclean : clean
	$(RM) $(NAME)
re : fclean all

.PHONY: all clean fclean re
-include $(DEPS)
