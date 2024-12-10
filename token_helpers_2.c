/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_helpers_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 09:17:24 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/14 09:18:19 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_strcspn(char *str, unsigned char target)
{
	int	count;

	count = 0;
	while (str[count] && (unsigned char)str[count] != target)
		count++;
	return (count);
}

int	ft_argc(char **matrix)
{
	int	i;

	i = 0;
	while (matrix && matrix[i])
		i++;
	return (i);
}

void	*ft_error(char *inf)
{
	ft_putstr_fd(inf, 2);
	write (1, "\n", 1);
	return (NULL);
}

int	ft_is_sep(char c)
{
	return (c == '>' || c == '<' || c == '|');
}

int	ft_is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}
