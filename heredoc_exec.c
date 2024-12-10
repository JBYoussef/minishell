/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 13:11:57 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/08 13:12:14 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_get_other_pipe_side(char ***runner, t_cmd **cmd)
{
	(*runner)++;
	(*cmd)->node->next = (t_cmd_node *)ft_calloc(1, sizeof(t_cmd_node));
	if (!(*cmd)->node->next)
		return (1);
	(*cmd)->node->next->prev = (*cmd)->node;
	(*cmd)->node = (*cmd)->node->next;
	return (0);
}

void	ft_get_redirects(char ***runner, t_cmd **cmd)
{
	int	sep_pos;

	sep_pos = ft_find_separator(*runner, 1);
	if (sep_pos)
	{
		(*cmd)->node->redirects = ft_matrix_n_dup(*runner, sep_pos);
		ft_expand_heredocs((*cmd)->node->redirects, cmd);
		*runner += sep_pos;
	}
}

void	ft_get_command(char ***runner, t_cmd **cmd)
{
	int	sep_pos;

	sep_pos = ft_find_sep(*runner);
	if (sep_pos > 0)
	{
		(*cmd)->node->command = ft_matrix_n_dup(*runner, sep_pos);
		*runner += sep_pos;
	}
}

int	ft_get_heredocs(t_cmd **cmd, char **tokens)
{
	char	**runner;

	(*cmd)->node = (t_cmd_node *)ft_calloc(1, sizeof(t_cmd_node));
	if (!(*cmd)->node)
		return (1);
	runner = tokens;
	while (runner && *runner)
	{
		ft_get_command(&runner, cmd);
		if (*runner && ft_strcmp(*runner, "|"))
		{
			ft_get_redirects(&runner, cmd);
		}
		if (*runner)
		{
			if (ft_get_other_pipe_side(&runner, cmd))
				return (1);
		}
	}
	return (0);
}
