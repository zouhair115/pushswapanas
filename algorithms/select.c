/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   select.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/04 17:39:47 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static float	compute_disorder(t_list *stack_a)
{
	t_node	*node_i;
	t_node	*node_j;
	long	mistakes;
	long	pairs;

	mistakes = 0;
	pairs = 0;
	node_i = stack_a->head;
	while (node_i)
	{
		node_j = node_i->next;
		while (node_j)
		{
			pairs++;
			if (node_i->num > node_j->num)
				mistakes++;
			node_j = node_j->next;
		}
		node_i = node_i->next;
	}
	if (pairs == 0)
		return (0.0f);
	return ((float)mistakes / (float)pairs * 100.0f);
}

int	pick_strategy(int flags[BENCH_IDX + 1], float disorder)
{
	if (flags[SIMPLE_IDX])
		return (SIMPLE_IDX);
	if (flags[MEDIUM_IDX])
		return (MEDIUM_IDX);
	if (flags[COMPLEX_IDX])
		return (COMPLEX_IDX);
	if (disorder < 0.2f)
		return (SIMPLE_IDX);
	if (disorder < 0.5f)
		return (MEDIUM_IDX);
	return (COMPLEX_IDX);
}

void	print_algorithm(t_list *stack_a, t_list *stack_b,
		int flags[BENCH_IDX + 1])
{
	size_t	ops[RRR + 1];
	float	disorder;
	int		algo;

	ft_bzero(ops, sizeof(ops));
	disorder = compute_disorder(stack_a);
	algo = pick_strategy(flags, disorder);
	if (algo == SIMPLE_IDX)
		simple(stack_a, stack_b, ops);
	else if (algo == MEDIUM_IDX)
		medium(stack_a, stack_b, ops);
	else
		complex(stack_a, stack_b, ops);
	if (flags[BENCH_IDX])
		print_bench(flags, disorder, ops);
}
