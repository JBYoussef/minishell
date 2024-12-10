/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 11:03:19 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/28 11:03:49 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pipe_last(char *str, int len)
{
	len--;
	while (ft_is_space(str[len]))
		len--;
	if (str[len] == '|')
		return (1);
	return (0);
}

int	ft_write_the_cmd(char **input, char **old_line, int fd)
{
	int	len;

	len = ft_strlen(*input);
	if (**input && **input != ' '
		&& old_line[0][ft_strlen(old_line[0]) - 1] != ' ')
		write(fd, " ", 1);
	write(fd, *input, len);
	if (len > 0 && (!ft_pipe_last(input[0], len) || input[0][0] == '|'))
		return (1);
	if (**input)
	{
		if (**input != ' ')
			*input = ft_strjoin_free((char *[]){" ", NULL}, input, 2);
		*input = ft_strjoin_free(old_line, input, 3);
		add_history(*input);
		*old_line = *input;
		ft_manage_ptrs(old_line, 1);
	}
	else
		free(*input);
	return (0);
}

int	ft_heredoc_pipe(int fd, char *st_line)
{
	char	*input;
	char	*old_line;

	old_line = ft_strdup(st_line);
	ft_manage_ptrs(&old_line, 1);
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		input = readline("> ");
		if (!input)
		{
			ft_fprintf(2, "minish: syntax error: unexpected end of file\n");
			ft_manage_ptrs(NULL, -1);
			return (-1);
		}
		else
		{
			if (ft_write_the_cmd(&input, &old_line, fd))
				break ;
		}
	}
	free(input);
	ft_manage_ptrs(NULL, -1);
	return (0);
}
