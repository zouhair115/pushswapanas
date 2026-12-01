NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

COMMON_SRCS	= parsing/parse_input.c \
			  utils/ft_str.c utils/ft_split.c utils/ft_atoi.c utils/ft_put.c \
			  utils/ft_math.c utils/ft_lst.c utils/stack_utils.c \

ALGO_SRCS	= main.c \
			  algorithms/algo_utils.c algorithms/cost.c algorithms/targets.c \
			  algorithms/moves.c algorithms/turk.c algorithms/simple.c \
			  algorithms/medium.c algorithms/select.c algorithms/bench.c \
			  operations/swap_ops.c operations/push_ops.c \
			  operations/rotate_ops.c operations/reverse_ops.c

BONUS_SRCS	= bonus/checker.c bonus/get_next_line.c bonus/get_next_line_utils.c $(COMMON_SRCS)

SRCS		= $(ALGO_SRCS) $(COMMON_SRCS)
OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
