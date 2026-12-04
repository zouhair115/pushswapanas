/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:31:59 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/04 18:07:18 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_list	stack_a;
	t_list	stack_b;
	int		flags[BENCH_IDX + 1];

	if (argc < 2)
		return (0);
	ft_bzero(&stack_a, sizeof(t_list));
	ft_bzero(&stack_b, sizeof(t_list));
	ft_bzero(flags, sizeof(flags));
	if (parse_input(argc, argv, &stack_a, flags) < 0
		|| check_duplicate(&stack_a) == -1)
	{
		ft_lstclear(&stack_a);
		ft_printf(2, "Error\n");
		return (1);
	}
	if (stack_a.size > 0)
		print_algorithm(&stack_a, &stack_b, flags);
	ft_lstclear(&stack_a);
	ft_lstclear(&stack_b);
	return (0);
}
