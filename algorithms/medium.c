/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/11/07 12:00:00 by login1           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	assign_rank(t_list *a)
{
	t_node	*cur;
	t_node	*other;
	int		rank;

	cur = a->head;
	while (cur)
	{
		rank = 0;
		other = a->head;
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

static void	push_window(t_list *a, t_list *b, int window, size_t ops[RRR + 1])
{
	int	i;

	i = 0;
	while (a->size > 0)
	{
		if (a->head->target_index <= i)
		{
			push_pb(b, a, ops);
			rotate_rb(b, ops);
			i++;
		}
		else if (a->head->target_index <= i + window)
		{
			push_pb(b, a, ops);
			i++;
		}
		else
			rotate_ra(a, ops);
	}
}

void	medium(t_list *a, t_list *b, size_t ops[RRR + 1])
{
	t_node	*max;

	if (is_sorted(a))
		return ;
	if (a->size <= 3)
	{
		sort_three(a, ops);
		return ;
	}
	assign_rank(a);
	push_window(a, b, sqrt_int(a->size) * 3 / 2, ops);
	while (b->size > 0)
	{
		assign_index(a, b);
		max = find_max_node(b);
		rotate_num(rotation_cost(max->index, b->size), b, 'b', ops);
		push_pa(b, a, ops);
	}
}
