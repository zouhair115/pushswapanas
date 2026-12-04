/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/03 13:03:04 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	simple(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1])
{
	t_node	*min;

	while (stack_a->size > 3 && !is_sorted(stack_a))
	{
		assign_index(stack_a, stack_b);
		min = find_min_node(stack_a);
		rotate_num(rotation_cost(min->index, stack_a->size), stack_a, 'a', ops);
		push_pb(stack_b, stack_a, ops);
	}
	sort_three(stack_a, ops);
	while (stack_b->size > 0)
		push_pa(stack_b, stack_a, ops);
}
