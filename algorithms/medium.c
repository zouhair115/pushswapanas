/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/04 17:34:10 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	assign_rank(t_list *stack_a)
{
	t_node	*cur;
	t_node	*other;
	int		rank;

	cur = stack_a->head;
	while (cur)
	{
		rank = 0;
		other = stack_a->head;
		while (other)
		{
			if (other->num < cur->num)
				rank++;
			other = other->next;
		}
		cur->target_index = rank;
		cur = cur->next;
	}
}

static int	sqrt_int(int n)
{
	int	r;

	r = 0;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

static void	push_window(t_list *stack_a, t_list *stack_b,
		int window, size_t ops[RRR + 1])
{
	int	i;

	i = 0;
	while (stack_a->size > 0)
	{
		if (stack_a->head->target_index <= i)
		{
			push_pb(stack_b, stack_a, ops);
			rotate_rb(stack_b, ops);
			i++;
		}
		else if (stack_a->head->target_index <= i + window)
		{
			push_pb(stack_b, stack_a, ops);
			i++;
		}
		else
			rotate_ra(stack_a, ops);
	}
}

void	medium(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1])
{
	t_node	*max;

	if (is_sorted(stack_a))
		return ;
	if (stack_a->size <= 3)
	{
		sort_three(stack_a, ops);
		return ;
	}
	assign_rank(stack_a);
	push_window(stack_a, stack_b, sqrt_int(stack_a->size) * 3 / 2, ops);
	while (stack_b->size > 0)
	{
		assign_index(stack_a, stack_b);
		max = find_max_node(stack_b);
		rotate_num(rotation_cost(max->index, stack_b->size), stack_b, 'b', ops);
		push_pa(stack_b, stack_a, ops);
	}
}
