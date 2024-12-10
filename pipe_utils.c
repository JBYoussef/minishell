/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/26 11:08:17 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/26 11:08:28 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_father_side(int *fd, pid_t pid, t_cmd **cmd)
{
	int		status;
	char	*tmp;
	char	*buffer;

	close(fd[1]);
	signal(SIGINT, ft_handler_son);
	waitpid(pid, &status, 0);
	(*cmd)->status = ft_get_exit_status(status);
	if ((*cmd)->status == 255)
	{
		close(fd[0]);
		return (NULL);
	}
	buffer = NULL;
	tmp = get_next_line(fd[0]);
	while (tmp)
	{
		buffer = ft_strjoin_free(&buffer, &tmp, 3);
		tmp = get_next_line(fd[0]);
	}
	close(fd[0]);
	return (buffer);
}

char	*ft_complete_pipeline(t_cmd **cmd, char *input)
{
	int		status;
	int		fd[2];
	pid_t	pid;

	if (pipe(fd) == -1)
		return (NULL);
	pid = fork();
	if (pid < 0)
	{
		close(fd[0]);
		close(fd[1]);
		return (NULL);
	}
	if (!pid)
	{
		close(fd[0]);
		signal(SIGINT, ft_handle_sigpipe);
		ft_manage_ptrs(cmd, 3);
		status = ft_heredoc_pipe(fd[1], input);
		close(fd[1]);
		exit(status);
	}
	return (ft_father_side(fd, pid, cmd));
}

int	ft_handle_token_right(char ***token, char *missing_side, char **input)
{
	char	**token_right;
	char	**new_token;
	int		len;
	int		count;

	token_right = ft_tokenize(missing_side);
	*input = ft_strjoin_free(input, &missing_side, 3);
	if (!token_right)
		return (1);
	len = ft_argc(*token);
	new_token = ft_matrix_n_dup(*token, len + ft_argc(token_right));
	if (!new_token)
	{
		ft_free_matrix(token_right);
		return (1);
	}
	count = 0;
	while (token_right[count])
		new_token[len++] = token_right[count++];
	new_token[len] = NULL;
	free(token_right);
	ft_free_matrix(*token);
	*token = new_token;
	return (0);
}

int	ft_pipe_complete(char ***token, char **input, t_cmd **cmd)
{
	int		len;
	char	*missing_side;

	len = ft_argc(*token);
	if (len > 1 && !ft_strcmp(token[0][len - 1], "|"))
	{
		missing_side = ft_complete_pipeline(cmd, *input);
		if (!missing_side)
			return (1);
		if (ft_handle_token_right(token, missing_side, input))
			return (1);
		(*cmd)->ptr[1] = input;
		if ((*cmd)->status == 130)
			return (1);
	}
	return (0);
}
