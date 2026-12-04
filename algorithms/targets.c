/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   targets.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/03 13:22:12 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
/*return the best cost of element*/
t_node	*find_cheapest(t_list *list)
{
	t_node	*cur;
	t_node	*best;

	best = list->head;
	cur = list->head;
	while (cur)
	{
		if (cur->total_cost < best->total_cost)
			best = cur;
		cur = cur->next;
	}
	return (best);
}

t_node	*find_next_bigger(t_list *stack_a, int num)
{
	t_node	*cur;
	t_node	*best;

	best = NULL;
	cur = stack_a->head;
	while (cur)
	{
		if (cur->num > num && (!best || cur->num < best->num))
			best = cur;
		cur = cur->next;
	}
	return (best);
}

t_node	*find_next_smaller(t_list *stack_b, int num)
{
	t_node	*cur;
	t_node	*best;

	best = NULL;
	cur = stack_b->head;
	while (cur)
	{
		if (cur->num < num && (!best || cur->num > best->num))
			best = cur;
		cur = cur->next;
	}
	return (best);
}

/*tat9aleb fi asgaar ra9m fi stack*/
void	find_target(t_list *stack_a, t_list *stack_b)
{
	t_node	*cur;
	t_node	*target;

	cur = stack_a->head;
	while (cur)
	{
		target = find_next_smaller(stack_b, cur->num);
		if (!target)
			target = find_max_node(stack_b);
		cur->target_index = target->index;
		cur = cur->next;
	}
}

/*closset bigger number*/
void	find_target_b_to_a(t_list *stack_b, t_list *stack_a)
{
	t_node	*cur;
	t_node	*target;

	cur = stack_b->head;
	while (cur)
	{
		target = find_next_bigger(stack_a, cur->num);
		if (!target)
			target = find_min_node(stack_a);
		cur->target_index = target->index;
		cur = cur->next;
	}
}
