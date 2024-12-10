/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 08:18:37 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/31 08:18:38 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_command(t_cmd **cmd)
{
	char	**cmd_line;
	int		done;

	cmd_line = (*cmd)->node->command;
	if (!cmd_line)
	{
		ft_update_env(cmd, "_=", "");
		return ;
	}
	ft_update_env(cmd, "_=", cmd_line[ft_argc(cmd_line) - 1]);
	if (!*cmd_line)
		return ;
	done = 0;
	ft_env_commands(cmd, cmd_line, &done);
	if (done == 1)
	{
		done = 0;
		ft_other_commands(cmd, cmd_line, &done);
		if (done == 1)
			ft_exec_path(cmd_line, cmd);
	}
}

void	ft_exec_cmd_line(t_cmd **cmd)
{
	if ((*cmd)->node->redirects)
		ft_handle_redirections(cmd);
	if ((*cmd)->node->file_stdout == -1)
		return ;
	else if ((*cmd)->node->file_error)
	{
		ft_fprintf(2, "minish: %s: ", (*cmd)->node->file_error);
		ft_fprintf(2, "No such file or directory\n");
		(*cmd)->status = 1;
		return ;
	}
	if ((*cmd)->node->file_stdout > 0)
		ft_exec_with_redirections(cmd);
	else
	{
		if ((*cmd)->node->file_stdin > 0)
		{
			ft_exec_with_input(cmd);
		}
		else
		{
			ft_command(cmd);
		}
	}
}

void	ft_manage_cmd_line(t_cmd **cmd)
{
	if ((*cmd)->pipe_on && (*cmd)->pipe_fd[1] != -1)
	{
		if ((*cmd)->pipe_fd[0] != -1)
			close((*cmd)->pipe_fd[0]);
		dup2((*cmd)->pipe_fd[1], STDOUT_FILENO);
		close((*cmd)->pipe_fd[1]);
	}
	if (!(*cmd)->node->sig_stop)
		ft_exec_cmd_line(cmd);
	if ((*cmd)->pipe_on)
	{
		rl_clear_history();
		free(*(char **)(*cmd)->ptr[0]);
		while ((*cmd)->node->prev)
			(*cmd)->node = (*cmd)->node->prev;
		ft_free_node(&(*cmd)->node);
		ft_free_matrix((*cmd)->env);
	}
}

void	ft_exec(t_cmd **cmd)
{
	int		saved_std[2];

	(*cmd)->pipe_fd[0] = -1;
	(*cmd)->pipe_fd[1] = -1;
	saved_std[0] = dup(STDIN_FILENO);
	saved_std[1] = dup(STDOUT_FILENO);
	while ((*cmd)->node->prev)
		(*cmd)->node = (*cmd)->node->prev;
	if ((*cmd)->node->next)
		ft_pipeline(cmd);
	else
	{
		(*cmd)->last_cmd = 1;
		ft_manage_cmd_line(cmd);
	}
	while ((*cmd)->node->prev)
		(*cmd)->node = (*cmd)->node->prev;
	while (waitpid(-1, NULL, 0) > 0)
		;
	dup2(saved_std[0], STDIN_FILENO);
	dup2(saved_std[1], STDOUT_FILENO);
	close(saved_std[0]);
	close(saved_std[1]);
}
