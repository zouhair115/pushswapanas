/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login1 <login1@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:00 by login1            #+#    #+#             */
/*   Updated: 2026/12/04 17:28:58 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

/* tata5od string twal flag o tat checkez 
m3a flag medifini fil programme twalna*/

static int	flag_index(const char *str)
{
	if (!ft_strcmp(str, SIMPLE_FLAG))
		return (SIMPLE_IDX);
	if (!ft_strcmp(str, MEDIUM_FLAG))
		return (MEDIUM_IDX);
	if (!ft_strcmp(str, COMPLEX_FLAG))
		return (COMPLEX_IDX);
	if (!ft_strcmp(str, ADAPTIVE_FLAG))
		return (ADAPTIVE_IDX);
	if (!ft_strcmp(str, BENCH_FLAG))
		return (BENCH_IDX);
	return (-1);
}

/*vérifier wach tactiver le flag*/
static int	parse_flag(const char *str, int flags[BENCH_IDX + 1])
{
	int	idx;
	int	i;

	idx = flag_index(str);
	if (idx < 0)
		return (-1);
	i = 0;
	while (idx != BENCH_IDX && i < BENCH_IDX)
	{
		if (flags[i] != 0 && i != idx)
			return (-1);
		i++;
	}
	flags[idx] = 1;
	return (0);
}

/*decouper une chaîne de caractères par 'espace' et traiter chaque flague a*/
static int	add_arg(t_list *stack_a, const char *arg)
{
	char	**tab;
	int		i;

	tab = ft_split(arg, ' ');
	if (!tab || !tab[0])
	{
		ft_free_split(tab);
		return (-1);
	}
	i = 0;
	while (tab[i])
	{
		if (ft_atoi(tab[i], stack_a) == -1)
		{
			ft_lstclear(stack_a);
			ft_free_split(tab);
			return (-1);
		}
		i++;
	}
	ft_free_split(tab);
	return (0);
}

/* ta dour 3la arguments kamlin min 1 tal (ac - 1) */
int	parse_input(int argc, char **argv, t_list *stack_a,
		int flags[BENCH_IDX + 1])
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (parse_flag(argv[i], flags) < 0)
				return (-1);
		}
		else if (add_arg(stack_a, argv[i]) < 0)
			return (-1);
		i++;
	}
	return (0);
}
