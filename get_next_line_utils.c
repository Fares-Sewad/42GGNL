/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fsewad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 11:50:38 by fsewad            #+#    #+#             */
/*   Updated: 2026/12/20 11:50:40 by fsewad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*join(char const *s1, char const *s2)
{
	char	*ptr;
	size_t	len1;
	size_t	len2;

	if (!s1 || !s2)
		return (NULL);
	len1 = stlen((char *) s1);
	len2 = stlen((char *) s2);
	ptr = malloc(len1 + len2 + 1);
	if (!ptr)
		return (NULL);
	mcpy(ptr, s1, len1);
	mcpy(&ptr[len1], s2, len2);
	ptr[len1 + len2] = '\0';
	return (ptr);
}

char	*stdup(const char *s)
{
	char	*pt;
	size_t	len;

	len = stlen((char *) s);
	pt = (char *) malloc(len + 1);
	if (!pt)
		return (NULL);
	mcpy(pt, s, len + 1);
	return (pt);
}

size_t	stlen(const char *str)
{
	size_t	count;

	count = 0;
	while (str[count] != '\0')
		count++;
	return (count);
}

void	*mcpy(void *dest, const void *src, size_t n)
{
	const unsigned char	*sptr;
	unsigned char		*ptr;

	if (!dest && !src)
		return (NULL);
	sptr = (const unsigned char *) src;
	ptr = dest;
	while (n--)
		*ptr++ = *sptr++;
	return (dest);
}

char	*stchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if (*s == (char)c)
		return ((char *)s);
	return (NULL);
}
