NAME	= push_swap

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
RM		= rm -f

SRCS	= main.c \
		parse.c \
		parse_utils.c \
		stack_init.c \
		stack_ops.c \
		stack_utils.c \
		stack_print.c \
		ops_log.c \
		ops_print.c \
		ops_push.c \
		ops_reverse.c \
		ops_rotate.c \
		ops_swap.c \
		sort_small.c \
		sort_utils.c \
		sort_simple.c \
		sort_medium.c \
		sort_complex.c \
		sort_dispatch.c \
		bench.c \
		bench_info.c \
		bench_utils.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
