/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 09:50:55 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/04 17:32:25 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../push_swap.h"

int	check(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (-1);
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (-1);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		i++;
	}
	return (0);
}

static int	append_digit(long *count, int digit, long limit)
{
	if (*count > (limit - digit) / 10)
		return (-1);
	*count = *count * 10 + digit;
	return (0);
}

static int	parse_number(const char *str, long *number)
{
	long	limit;
	long	count;
	int		i;
	int		nega;

	i = 0;
	nega = (str[0] == '-');
	limit = 2147483647L;
	if (nega)
		limit = 2147483648L;
	if (str[i] == '-' || str[i] == '+')
		i++;
	count = 0;
	while (str[i])
	{
		if (append_digit(&count, str[i] - '0', limit) == -1)
			return (-1);
		i++;
	}
	if (nega)
		count = -count;
	*number = count;
	return (0);
}

int	ft_atoi(const char *str, t_list *stack_a)
{
	long	count;
	t_node	*node;

	if (check(str) == -1)
		return (-1);
	if (parse_number(str, &count) == -1)
		return (-1);
	node = ft_lstnew((int)count);
	if (!node)
		return (-1);
	ft_lstadd_back(stack_a, node);
	return (0);
}
