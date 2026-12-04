/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parsing.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 23:43:20 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/03 15:59:26 by hael-ans         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_parsing(int fd, int format, va_list args)
{
	int	sing;

	sing = 0;
	if (format == 'c')
		sing = ft_putchar(fd, va_arg(args, int));
	else if (format == 's')
		sing = ft_putstr(fd, va_arg(args, char *));
	else if (format == 'd' || format == 'i')
		sing = ft_putnbr(fd, va_arg(args, int));
	else if (format == 'u')
		sing = ft_putunsigned(fd, va_arg(args, unsigned int));
	else if (format == 'p')
		sing = ft_putpoint(fd, va_arg(args, void *));
	else if (format == 'x')
		sing = ft_puthex(fd, va_arg(args, unsigned int));
	else if (format == 'X')
		sing = ft_puthexx(fd, va_arg(args, unsigned int));
	else if (format == 'f')
		sing = ft_float(fd, (float)va_arg(args, double));
	else if (format == '%')
		sing = ft_putchar(fd, '%');
	return (sing);
}
