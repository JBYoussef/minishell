/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_helpers_4.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 16:18:15 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/14 16:18:34 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
	{
		i++;
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int	ft_error_token(char *info, char **tokens)
{
	write(2, info, ft_strlen(info));
	ft_free_matrix(tokens);
	return (-1);
}

void	ft_handle_sigpipe(int signo)
{
	(void)signo;
	ft_manage_ptrs(NULL, -1);
	exit(130);
}
