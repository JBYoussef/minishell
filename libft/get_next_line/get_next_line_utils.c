/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/31 14:50:55 by jbofengo          #+#    #+#             */
/*   Updated: 2024/05/31 14:50:57 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new_str;
	size_t	s1_sz;
	size_t	s2_sz;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	s1_sz = ft_strlen(s1);
	s2_sz = ft_strlen(s2);
	new_str = (char *)malloc(s1_sz + s2_sz + 1);
	if (!new_str)
		return (NULL);
	ft_memcpy(new_str, s1, s1_sz);
	ft_memcpy(new_str + s1_sz, s2, s2_sz);
	new_str[s1_sz + s2_sz] = '\0';
	return (new_str);
}

char	*ft_return_line(char *s)
{
	int		count;
	char	*new;

	if (!s)
		return (NULL);
	count = 0;
	while (s[count] && s[count] != '\n')
		count++;
	new = (char *)malloc(count + 2);
	if (!new)
		return (NULL);
	ft_memcpy(new, s, count);
	if (s[count] == '\n')
	{
		new[count] = s[count];
		count++;
	}
	new[count] = '\0';
	return (new);
}

size_t	ft_strlen(const char *str)
{
	size_t	count;

	count = 0;
	while (str && str[count])
		count++;
	return (count);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t				i;
	unsigned char		*d;
	const unsigned char	*s;

	if (!dest && !src)
		return (NULL);
	d = (unsigned char *)dest;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dest);
}

char	*ft_strdup(const char *s)
{	
	size_t	len;
	char	*dup;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	dup = (char *)malloc(len + 1);
	if (!dup)
		return (NULL);
	ft_memcpy(dup, s, len + 1);
	return (dup);
}
