/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 11:01:07 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/15 11:01:19 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_current_node(t_cmd_node **node_to_free)
{
	t_cmd_node	*node;

	node = *node_to_free;
	if (!node)
		return ;
	if (node->command)
		ft_free_matrix(node->command);
	if (node->file_error)
		free(node->file_error);
	if (node->redirects)
		ft_free_matrix(node->redirects);
	free(node);
	*node_to_free = NULL;
}

void	ft_free_node(t_cmd_node **node)
{
	t_cmd_node	*next;

	if (!node || !*node)
		return ;
	while (*node)
	{
		next = (*node)->next;
		ft_free_current_node(node);
		*node = next;
	}
}

void	ft_call_pipe_left_cmd(t_cmd **cmd, int pipe_in)
{
	if (pipe_in != -1)
	{
		dup2(pipe_in, STDIN_FILENO);
		close(pipe_in);
	}
	ft_manage_cmd_line(cmd);
	if ((*cmd)->last_cmd)
		exit((*cmd)->status);
	exit(EXIT_SUCCESS);
}

void	ft_process_command(t_cmd **cmd, int pipe_in)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid == -1)
	{
		perror("Erro no fork()");
		return ;
	}
	else if (pid == 0)
	{
		ft_call_pipe_left_cmd(cmd, pipe_in);
	}
	else if (pid > 0)
	{
		if ((*cmd)->last_cmd)
		{
			waitpid(pid, &status, 0);
			(*cmd)->status = ft_get_exit_status(status);
		}
		close((*cmd)->pipe_fd[1]);
		if (pipe_in != -1)
			close(pipe_in);
	}
}

void	ft_pipeline(t_cmd **cmd)
{
	int		pipe_in;

	pipe_in = -1;
	(*cmd)->pipe_on = 1;
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	while ((*cmd)->node)
	{
		if ((*cmd)->node->next)
		{
			if (pipe((*cmd)->pipe_fd) == -1)
				return ;
			ft_process_command(cmd, pipe_in);
			pipe_in = (*cmd)->pipe_fd[0];
			close((*cmd)->pipe_fd[1]);
		}
		else
		{
			(*cmd)->last_cmd = 1;
			ft_process_command(cmd, pipe_in);
			break ;
		}
		(*cmd)->node = (*cmd)->node->next;
	}
}
