/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anarbia <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:03:42 by anarbia           #+#    #+#             */
/*   Updated: 2026/11/18 10:33:57 by anarbia          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

size_t	gnl_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*gnl_strchr(const char *str, int c)
{
	size_t	i;

	i = 0;
	if (!str)
		return (NULL);
	while (str[i])
	{
		if (str[i] == (char)c)
			return ((char *)&str[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&str[i]);
	return (NULL);
}

void	*gnl_memcpy(void *dst, const void *src, size_t n)
{
	size_t				i;
	const unsigned char	*s;
	unsigned char		*d;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

char	*gnl_substr(const char *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	slen;

	if (!s)
		return (NULL);
	slen = gnl_strlen(s);
	if (start >= slen)
		len = 0;
	else if (len > slen - start)
		len = slen - start;
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	if (len > 0)
		gnl_memcpy(sub, s + start, len);
	sub[len] = '\0';
	return (sub);
}

char	*gnl_strjoin(const char *s1, const char *s2)
{
	char	*res;
	size_t	l1;
	size_t	l2;

	l1 = gnl_strlen(s1);
	l2 = gnl_strlen(s2);
	res = malloc(l1 + l2 + 1);
	if (!res)
		return (NULL);
	if (l1 > 0)
		gnl_memcpy(res, s1, l1);
	if (l2 > 0)
		gnl_memcpy(res + l1, s2, l2);
	res[l1 + l2] = '\0';
	return (res);
}
