/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_helpers_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 11:49:02 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/25 11:49:15 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_heredoc_get(char ***redirects, int *fd, t_cmd **cmd)
{
	char	*red;

	if (*fd > 0)
		close(*fd);
	red = *(*redirects + 2);
	redirects[0][2] = NULL;
	ft_remove_quotes(redirects);
	redirects[0][2] = red;
	*fd = ft_heredoc(*(*redirects + 1), cmd);
	if (*fd == -1)
		return (-1);
	return (0);
}

void	ft_save_heredoc(char ***redirects, int *fd, t_cmd **cmd)
{
	int		sep_type;

	sep_type = 3;
	while (sep_type == 3)
	{
		if (!ft_strcmp(**redirects, "<<"))
		{
			if (ft_heredoc_get(redirects, fd, cmd))
				return ;
		}
		else
		{
			if (*fd > 0)
				close(*fd);
			*fd = -1;
		}
		*redirects += 2;
		if (*redirects == NULL)
			break ;
		sep_type = ft_is_separator(**redirects);
	}
}

void	ft_expand_heredocs(char **redirects, t_cmd **cmd)
{
	int	sep_pos;
	int	fd;

	if (!redirects || !*redirects)
		return ;
	sep_pos = ft_find_separator(redirects, 3);
	redirects += sep_pos;
	fd = -1;
	while (*redirects)
	{
		ft_save_heredoc(&redirects, &fd, cmd);
		if (fd == -1)
			break ;
		sep_pos = ft_find_separator(redirects, 3);
		redirects += sep_pos;
	}
	(*cmd)->node->file_stdin = fd;
}
