/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_util.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:57:03 by anarbia           #+#    #+#             */
/*   Updated: 2026/12/04 18:21:52 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

static void	do_swap(t_list *l)
{
	int	tmp;

	if (!l || !l->head || !l->head->next)
		return ;
	tmp = l->head->num;
	l->head->num = l->head->next->num;
	l->head->next->num = tmp;
}

int	is_sorted(t_list *a)
{
	t_node	*cur;

	cur = a->head;
	while (cur && cur->next)
	{
		if (cur->num > cur->next->num)
			return (0);
		cur = cur->next;
	}
	return (1);
}

static int	exec_rrotation(char *line, t_list *a, t_list *b)
{
	if (!ft_strcmp(line, "rra\n"))
		stack_rrotate(a);
	else if (!ft_strcmp(line, "rrb\n"))
		stack_rrotate(b);
	else if (!ft_strcmp(line, "rrr\n"))
		return (stack_rrotate(a), stack_rrotate(b), 1);
	else
		return (0);
	return (1);
}

int	exec_cmd(char *line, t_list *a, t_list *b)
{
	if (!ft_strcmp(line, "sa\n"))
		do_swap(a);
	else if (!ft_strcmp(line, "sb\n"))
		do_swap(b);
	else if (!ft_strcmp(line, "ss\n"))
		return (do_swap(a), do_swap(b), 1);
	else if (!ft_strcmp(line, "pa\n"))
	{
		if (b->size > 0)
			stack_push(a, stack_pop(b));
	}
	else if (!ft_strcmp(line, "pb\n"))
	{
		if (a->size > 0)
			stack_push(b, stack_pop(a));
	}
	else if (!ft_strcmp(line, "ra\n"))
		stack_rotate(a);
	else if (!ft_strcmp(line, "rb\n"))
		stack_rotate(b);
	else if (!ft_strcmp(line, "rr\n"))
		return (stack_rotate(a), stack_rotate(b), 1);
	else if (!exec_rrotation(line, a, b))
		return (0);
	return (1);
}
