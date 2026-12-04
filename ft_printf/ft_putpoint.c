/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putpoint.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 20:26:54 by hael-ans          #+#    #+#             */
/*   Updated: 2026/11/29 00:06:25 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putpoint(int fd, void *nb)
{
	unsigned long long int	nbr;
	int						len;
	int						sine;

	sine = 0;
	len = 0;
	if (!nb)
		return (ft_putstr(fd, "(nil)"));
	nbr = (unsigned long long )nb;
	sine = ft_putstr(fd, "0x");
	if (sine == -1)
		return (-1);
	len = ft_puthex(fd, nbr);
	if (len == -1)
		return (-1);
	return (len +2);
}
