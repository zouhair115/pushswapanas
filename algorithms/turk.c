/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/03 13:17:21 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	sort_three(t_list *stack_a, size_t ops[RRR + 1])
{
	t_node	*max;

	if (stack_a->size == 3)
	{
		max = find_max_node(stack_a);
		if (max == stack_a->head)
			rotate_ra(stack_a, ops);
		else if (max == stack_a->head->next)
			rotate_rra(stack_a, ops);
	}
	if (stack_a->size > 1 && stack_a->head->num > stack_a->head->next->num)
		swap_sa(stack_a->head, stack_a->head->next, ops);
}

void	sort_a_to_b(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1])
{
	t_node	*cheapest;

	assign_index(stack_a, stack_b);
	find_target(stack_a, stack_b);
	calculate_cost(stack_a, stack_b);
	cheapest = find_cheapest(stack_a);
	execute_moves(stack_a, stack_b, cheapest, ops);
}

void	sort_b_to_a(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1])
{
	t_node	*cheapest;

	assign_index(stack_a, stack_b);
	find_target_b_to_a(stack_b, stack_a);
	calculate_cost_b(stack_a, stack_b);
	cheapest = find_cheapest(stack_b);
	execute_moves_b(stack_a, stack_b, cheapest, ops);
}

void	final_rotate(t_list *stack_a, size_t ops[RRR + 1])
{
	t_node	*min;

	assign_index(stack_a, NULL);
	min = find_min_node(stack_a);
	rotate_num(rotation_cost(min->index, stack_a->size), stack_a, 'a', ops);
}

void	complex(t_list *stack_a, t_list *stack_b, size_t ops[RRR + 1])
{
	if (is_sorted(stack_a))
		return ;
	if (stack_a->size > 3)
		push_pb(stack_b, stack_a, ops);
	if (stack_a->size > 3)
		push_pb(stack_b, stack_a, ops);
	while (stack_a->size > 3)
		sort_a_to_b(stack_a, stack_b, ops);
	sort_three(stack_a, ops);
	while (stack_b->size > 0)
		sort_b_to_a(stack_a, stack_b, ops);
	final_rotate(stack_a, ops);
}
