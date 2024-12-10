/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 11:53:31 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/08 11:53:46 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_handler_heredoc(int signo)
{
	(void)signo;
	ft_manage_ptrs(NULL, 0);
	exit(130);
}

int	ft_is_separator(char *str)
{
	if (!str)
		return (0);
	if (!ft_strcmp("|", str))
		return (1);
	else if (!ft_strcmp(">", str) || !ft_strcmp(">>", str))
		return (2);
	else if (!ft_strcmp("<", str) || !ft_strcmp("<<", str))
		return (3);
	return (0);
}

int	ft_find_separator(char **cmd_line, int sep)
{
	int	i;

	if (!cmd_line)
		return (0);
	i = -1;
	while (cmd_line[++i])
	{
		if (ft_is_separator(cmd_line[i]) == sep)
			return (i);
	}
	return (i);
}

int	ft_find_sep(char **cmd_line)
{
	int	i;

	if (!cmd_line)
		return (0);
	i = -1;
	while (cmd_line[++i])
	{
		if (ft_is_separator(cmd_line[i]))
			return (i);
	}
	return (i);
}
