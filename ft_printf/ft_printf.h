/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hael-ans <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 10:46:28 by hael-ans          #+#    #+#             */
/*   Updated: 2026/12/04 17:52:32 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

int						ft_printf(int fd, const char *str, ...);
int						ft_parsing(int fd, int format, va_list args);
int						ft_putchar(int fd, int c);
int						ft_putstr(int fd, char *str);
int						ft_putnbr(int fd, long nb);
int						ft_putunsigned(int fd, unsigned int nbr);
int						ft_puthex(int fd, unsigned long nb);
int						ft_puthexx(int fd, unsigned long nb);
int						ft_putpoint(int fd, void *nb);
int						ft_float(int fd, float number);
unsigned int			ft_len_int(unsigned int nbr);
unsigned long long		ft_len_hex(unsigned long long hex);

#endif
