/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:41:09 by anarbia           #+#    #+#             */
/*   Updated: 2026/12/04 18:30:34 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

size_t	count_ops(size_t ops[RRR + 1])
{
	size_t	count;
	size_t	i;

	count = 0;
	i = 0;
	while (i <= RRR)
	{
		count += ops[i];
		i++;
	}
	return (count);
}

static void	init_names(char **flag, char **strategy)
{
	flag[0] = "Simple";
	flag[1] = "Medium";
	flag[2] = "Complex";
	flag[3] = "Adaptive";
	strategy[0] = "O(n²)";
	strategy[1] = "O(n√n)";
	strategy[2] = "O(n log n)";
}

static int	get_strategy(int flags[BENCH_IDX + 1],
		float disorder, int *strate)
{
	if (flags[SIMPLE_IDX])
		return (0);
	if (flags[MEDIUM_IDX])
		return (1);
	if (flags[COMPLEX_IDX])
		return (2);
	if (disorder < 20.0f)
		*strate = 0;
	else if (disorder < 50.0f)
		*strate = 1;
	else
		*strate = 2;
	return (3);
}

static void	print_ops(size_t ops[RRR + 1])
{
	ft_printf(2, "[bench] sa: %d sb: %d ss: %d "
		"pa: %d pb: %d\n",
		(int)ops[0], (int)ops[1], (int)ops[2], (int)ops[3], (int)ops[4]);
	ft_printf(2, "[bench] ra: %d rb: %d rr: %d "
		"rra: %d rrb: %d rrr: %d\n",
		(int)ops[5], (int)ops[6], (int)ops[7], (int)ops[8], (int)ops[9],
		(int)ops[10]);
}

void	print_bench(int flags[BENCH_IDX + 1],
		float disorder, size_t ops[RRR + 1])
{
	char	*flag[4];
	char	*strategy[3];
	int		strate;
	int		i;

	strate = 0;
	init_names(flag, strategy);
	i = get_strategy(flags, disorder, &strate);
	if (i < 3)
		strate = i;
	ft_printf(2, "[bench] disorder  :\t%f\n", disorder);
	ft_printf(2, "[bench] strategy  :\t%s / %s\n",
		flag[i], strategy[strate]);
	ft_printf(2, "[bench] total_ops :\t%d\n", (int)count_ops(ops));
	print_ops(ops);
}
