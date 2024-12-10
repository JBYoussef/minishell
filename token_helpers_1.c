/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_helpers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 08:23:15 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/03 08:23:26 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_process_sep(char **input)
{
	char	*token;

	if (**input == '>' && *(*input + 1) == '|')
	{
		token = ft_strndup(*input, 1);
		*input += 1;
	}
	else if (*(*input + 1) == **input && **input != '|')
		token = ft_strndup(*input, 2);
	else
		token = ft_strndup(*input, 1);
	*input += ft_strlen(token);
	return (token);
}

char	*ft_process_token(char **input, char *quote)
{
	char	*start;

	start = *input;
	while (**input && (*quote || (!ft_is_space(**input)
				&& !ft_is_sep(**input))))
	{
		if (!*quote && (**input == '"' || **input == '\''))
			*quote = **input;
		else if (*quote && (**input == *quote))
			*quote = 0;
		(*input)++;
	}
	return (ft_strndup(start, *input - start));
}

char	*ft_strchrs(const char *s, char *ch)
{
	int		i;

	while (*s)
	{
		i = 0;
		while (ch[i])
		{
			if (ch[i] == *s)
				return ((char *)s);
			i++;
		}
		s++;
	}
	if (*ch == '\0')
		return ((char *)s);
	return (NULL);
}

char	*ft_strjoin_free(char **str1, char **str2, char who)
{
	char	*new;

	new = ft_strjoin(*str1, *str2);
	if (*str1 && (who == 1 || who == 3))
	{
		free(*str1);
		str1 = NULL;
	}
	if (*str2 && (who == 2 || who == 3))
	{
		free(*str2);
		*str2 = NULL;
	}
	return (new);
}

char	*ft_strndup(char *str, size_t n)
{
	char	*new;
	size_t	size;

	if (!str)
		return (NULL);
	new = (char *)malloc(sizeof(char) * (n + 1));
	if (new == NULL)
	{
		printf("%ld\n", n);
		perror("Allocation Faileid!");
		exit (1);
	}
	size = 0;
	while (str[size] && size < n)
	{
		new[size] = str[size];
		size++;
	}
	new[size] = '\0';
	return (new);
}
