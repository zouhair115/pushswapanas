/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 19:09:38 by anarbia           #+#    #+#             */
/*   Updated: 2026/12/04 17:57:35 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

static int	read_cmd(char buf[6])
{
	int		i;
	ssize_t	read_byte;
	char	c;

	i = 0;
	while (1)
	{
		read_byte = read(0, &c, 1);
		if (read_byte < 0)
			return (-1);
		if (read_byte == 0)
		{
			if (i == 0)
				return (0);
			return (-1);
		}
		if (c == '\0')
			return (-1);
		if (i < 5)
			buf[i++] = c;
		if (c == '\n')
			break ;
	}
	buf[i] = '\0';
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
	char	buf[6];
	int		line;

	line = read_cmd(buf);
	while (line == 1)
	{
		if (!exec_cmd(buf, a, b))
			return (0);
		line = read_cmd(buf);
	}
	if (line == -1)
		return (0);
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
	if (parse_input(ac, av, &a, flags) || check_duplicate(&a)
		|| has_flags(flags) || a.size == 0)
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
