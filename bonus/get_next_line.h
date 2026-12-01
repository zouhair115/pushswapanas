/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 09:51:13 by anarbia           #+#    #+#             */
/*   Updated: 2026/11/18 10:15:38 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*gnl_strchr(const char *str, int c);
char	*gnl_substr(const char *s, unsigned int start, size_t len);
char	*gnl_strjoin(const char *s1, const char *s2);
size_t	gnl_strlen(const char *str);
void	*gnl_memcpy(void *dst, const void *src, size_t n);

#endif
