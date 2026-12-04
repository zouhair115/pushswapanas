NAME        = push_swap
BONUS_NAME  = checker

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g3 -fsanitize=address -fno-omit-frame-pointer

PRINTF_DIR  = ft_printf
PRINTF      = $(PRINTF_DIR)/libftprintf.a

ALGO_SRCS   = main.c \
              algorithms/algo_utils.c \
              algorithms/cost.c \
              algorithms/targets.c \
              algorithms/moves.c \
              algorithms/turk.c \
              algorithms/simple.c \
              algorithms/medium.c \
              algorithms/select.c \
              algorithms/bench.c \
              operations/swap_ops.c \
              operations/push_ops.c \
              operations/rotate_ops.c \
              operations/reverse_ops.c

COMMON_SRCS = parsing/parse_input.c \
              utils/ft_str.c \
              utils/ft_split.c \
              utils/ft_atoi.c \
              utils/ft_put.c \
              utils/ft_math.c \
              utils/ft_lst.c \
              utils/stack_utils.c \
              utils/check_duplicate.c

BONUS_SRCS = bonus/checker.c \
             bonus/checker_util.c \
             $(COMMON_SRCS)

SRCS        = $(ALGO_SRCS) $(COMMON_SRCS)
OBJS        = $(SRCS:.c=.o)
BONUS_OBJS  = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(PRINTF) -o $(NAME)

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS) $(PRINTF)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(PRINTF) -o $(BONUS_NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C $(PRINTF_DIR) clean

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)
	$(MAKE) -C $(PRINTF_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re
