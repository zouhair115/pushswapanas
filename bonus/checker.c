/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:09:38 by anarbia           #+#    #+#             */
/*   Updated: 2026/11/28 19:09:43 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"
#include "get_next_line.h"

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

static int	exec_cmd(char *line, t_list *a, t_list *b)
{
	if (!ft_strcmp(line, "sa\n"))
		do_swap(a);
	else if (!ft_strcmp(line, "sb\n"))
		do_swap(b);
	else if (!ft_strcmp(line, "ss\n"))
	{
		do_swap(a);
		do_swap(b);
	}
	else if (!ft_strcmp(line, "pa\n"))
		stack_push(a, stack_pop(b));
	else if (!ft_strcmp(line, "pb\n"))
		stack_push(b, stack_pop(a));
	else if (!ft_strcmp(line, "ra\n"))
		stack_rotate(a);
	else if (!ft_strcmp(line, "rb\n"))
		stack_rotate(b);
	else if (!ft_strcmp(line, "rr\n"))
	{
		stack_rotate(a);
		stack_rotate(b);
	}
	else if (!ft_strcmp(line, "rra\n"))
		stack_rrotate(a);
	else if (!ft_strcmp(line, "rrb\n"))
		stack_rrotate(b);
	else if (!ft_strcmp(line, "rrr\n"))
	{
		stack_rrotate(a);
		stack_rrotate(b);
	}
	else
		return (0);
	return (1);
}

static int	has_flags(int flags[BENCH_IDX + 1])
{
	int	i;

	i = 0;
	while (i <= BENCH_IDX)
	{
		if (flags[i])
			return (1);
		i++;
	}
	return (0);
}

static int	run_checker(t_list *a, t_list *b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (!exec_cmd(line, a, b))
		{
			free(line);
			get_next_line(-1);
			return (0);
		}
		free(line);
		line = get_next_line(0);
	}
	if (is_sorted(a) && b->size == 0)
		ft_putstr_fd(1, "OK\n");
	else
		ft_putstr_fd(1, "KO\n");
	return (1);
}

int	main(int ac, char **av)
{
	t_list	a;
	t_list	b;
	int		flags[BENCH_IDX + 1];

	if (ac < 2)
		return (0);
	ft_bzero(&a, sizeof(t_list));
	ft_bzero(&b, sizeof(t_list));
	ft_bzero(flags, sizeof(flags));
	if (parse_input(ac, av, &a, flags) || has_flags(flags) || a.size == 0)
		return (ft_lstclear(&a), ft_putstr_fd(2, "Error\n"), 1);
	if (!run_checker(&a, &b))
	{
		ft_lstclear(&a);
		ft_lstclear(&b);
		ft_putstr_fd(2, "Error\n");
		return (1);
	}
	ft_lstclear(&a);
	ft_lstclear(&b);
	return (0);
}
