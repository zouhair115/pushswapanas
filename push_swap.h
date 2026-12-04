/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:32:42 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/04 18:31:31 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <stdio.h>
# include <math.h>
# include "ft_printf/ft_printf.h"

# define SIMPLE_FLAG "--simple"
# define MEDIUM_FLAG "--medium"
# define COMPLEX_FLAG "--complex"
# define ADAPTIVE_FLAG "--adaptive"
# define BENCH_FLAG "--bench"

# define SIMPLE_IDX 0
# define MEDIUM_IDX 1
# define COMPLEX_IDX 2
# define ADAPTIVE_IDX 3
# define BENCH_IDX 4

# define SA 0
# define SB 1
# define SS 2
# define PA 3
# define PB 4
# define RA 5
# define RB 6
# define RR 7
# define RRA 8
# define RRB 9
# define RRR 10

typedef struct s_node
{
	int				num;
	int				index;
	int				target_index;
	int				cost_a;
	int				cost_b;
	int				total_cost;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_list
{
	int		size;//(b7al size_stack)
	t_node	*head;/*(Top of the stack)*/
	t_node	*tail;/*(Bottom of the stack)*/
}	t_list;

/* Algorithms */
void	simple(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);
void	medium(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);
void	complex(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);
int		pick_strategy(int flags[BENCH_IDX + 1], float disorder);
void	print_algorithm(t_list *stack_a, t_list *stack_b,
			int flags[BENCH_IDX + 1]);

/* Algorithm helpers */
int		get_stack_size(t_list *stack_a);
int		is_sorted(t_list *stack_a);
t_node	*find_min_node(t_list *stack_a);
t_node	*find_max_node(t_list *stack_a);
int		rotation_cost(int pos, int size);
void	rotate_num(int count, t_list *stack, char which,
			size_t ops[RRR + 1]);

/* Stack primitives (no output, no counting) */
t_node	*stack_pop(t_list *l);
void	stack_push(t_list *l, t_node *n);
void	stack_rotate(t_list *l);
void	stack_rrotate(t_list *l);

/* Operations */
void	swap_sa(t_node *stack_a, t_node *stack_b, size_t ops[RRR + 1]);
void	swap_sb(t_node *stack_a, t_node *stack_b, size_t ops[RRR + 1]);
void	swap_ss(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);

void	push_pa(t_list *stack_b, t_list *stack_a, size_t ops[RRR + 1]);
void	push_pb(t_list *stack_b, t_list *stack_a, size_t ops[RRR + 1]);

void	rotate_ra(t_list *stack_a, size_t ops[RRR + 1]);
void	rotate_rb(t_list *stack_b, size_t ops[RRR + 1]);
void	rotate_rr(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);

void	rotate_rra(t_list *stack_a, size_t ops[RRR + 1]);
void	rotate_rrb(t_list *stack_b, size_t ops[RRR + 1]);
void	rotate_rrr(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);

/* Utils */
int		is_valid_arg(const char *s);
int		ft_atoi(const char *s, t_list *stack_a);
int		ft_strcmp(const char *s1, const char *s2);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlen(const char *str);
char	*ft_substr(const char *s, unsigned int start, size_t len);
char	**ft_split(const char *s, char c);
void	ft_free_split(char **v);
void	ft_bzero(void *s, size_t n);
void	ft_lstadd_back(t_list *list, t_node *node);
void	ft_lstclear(t_list *list);
void	ft_putnbr_fd(int fd, int n);
void	ft_putstr_fd(int fd, const char *s);
t_node	*ft_lstnew(int num);
int		ft_abs(int n);
int		ft_max(int a, int b);
int		ft_min(int a, int b);
int		check_duplicate(t_list *lst);

/* Parsing */
int		parse_input(int argc, char **argv, t_list *stack_a,
			int flags[BENCH_IDX + 1]);
int		exec_cmd(char *line, t_list *a, t_list *b);

/* Turk sort (complex) */
void	assign_index(t_list *stack_a, t_list *stack_b);
void	calculate_cost(t_list *stack_a, t_list *stack_b);
void	calculate_cost_b(t_list *stack_a, t_list *stack_b);
t_node	*find_cheapest(t_list *list);

void	find_target(t_list *stack_a, t_list *stack_b);
void	find_target_b_to_a(t_list *stack_b, t_list *stack_a);
t_node	*find_next_bigger(t_list *stack_a, int num);
t_node	*find_next_smaller(t_list *stack_b, int num);

void	execute_rotations(t_list *stack_a, t_list *stack_b, t_node *cheapest,
			size_t ops[RRR + 1]);
void	execute_moves(t_list *stack_a, t_list *stack_b, t_node *cheapest,
			size_t ops[RRR + 1]);
void	execute_moves_b(t_list *stack_a, t_list *stack_b, t_node *cheapest,
			size_t ops[RRR + 1]);

void	sort_three(t_list *stack_a, size_t ops[RRR + 1]);
void	sort_a_to_b(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);
void	sort_b_to_a(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1]);
void	final_rotate(t_list *stack_a, size_t ops[RRR + 1]);

/* Benchmark */
void	print_bench(int flags[BENCH_IDX + 1], float disorder,
			size_t ops[RRR + 1]);

#endif
