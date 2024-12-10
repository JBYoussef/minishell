/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_content.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 10:19:36 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/18 10:19:48 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_process_heredoc(char *eof, const char *tmp_file, t_cmd **cmd)
{
	char	*expand;
	int		heredoc_fd;

	heredoc_fd = open(tmp_file, O_RDWR | O_CREAT | O_EXCL, 0600);
	if (heredoc_fd == -1)
	{
		ft_fprintf(2, "Failed to create heredoc file.\n%s\n", strerror(errno));
		return (-2);
	}
	expand = ft_process_heredoc_input(eof, cmd);
	while (expand)
	{
		if (*expand && (write(heredoc_fd, expand, ft_strlen(expand)) == -1
				|| write(heredoc_fd, "\n", 1) == -1))
		{
			free(expand);
			close(heredoc_fd);
			return (-1);
		}
		free(expand);
		ft_manage_ptrs(NULL, 1);
		expand = ft_process_heredoc_input(eof, cmd);
	}
	close(heredoc_fd);
	return (0);
}

void	ft_child_process(t_cmd **cmd, char **tmp_file, char *eof)
{
	int	tmp_fd;

	rl_clear_history();
	signal(SIGINT, ft_handler_heredoc);
	ft_manage_ptrs(tmp_file, 2);
	ft_manage_ptrs(cmd, 3);
	tmp_fd = ft_process_heredoc(eof, *tmp_file, cmd);
	ft_manage_ptrs(NULL, 4);
	if (tmp_fd < 0)
	{
		if (tmp_fd == -1)
			unlink(*tmp_file);
		exit(EXIT_FAILURE);
	}
	exit(0);
}

int	ft_parent_process(t_cmd **cmd, pid_t pid, char **tmp_file)
{
	int	tmp_fd;
	int	status;

	signal(SIGINT, ft_handler_son);
	waitpid(pid, &status, 0);
	(*cmd)->status = ft_get_exit_status(status);
	if ((*cmd)->status > 127)
	{
		(*cmd)->node->sig_stop = 1;
		unlink(*tmp_file);
		free(*tmp_file);
		return (-1);
	}
	tmp_fd = open(*tmp_file, O_RDONLY, 0600);
	unlink(*tmp_file);
	free(*tmp_file);
	if (tmp_fd == -1)
	{
		(*cmd)->status = 1;
		(*cmd)->node->sig_stop = 1;
		return (-1);
	}
	return (tmp_fd);
}

int	ft_heredoc(char *eof, t_cmd **cmd)
{
	pid_t	pid;
	char	*tmp_file;

	tmp_file = ft_itoa(getpid());
	tmp_file = ft_strjoin_free((char *[]){"/tmp/.heredoc_tmp", NULL},
			&tmp_file, 2);
	if (!tmp_file)
	{
		ft_fprintf(2, "Failed to allocate memory for heredoc file name\n");
		return (-1);
	}
	pid = fork();
	if (!pid)
	{
		ft_child_process(cmd, &tmp_file, eof);
	}
	else if (pid > 0)
	{
		return (ft_parent_process(cmd, pid, &tmp_file));
	}
	ft_fprintf(2, "%s\n", strerror(errno));
	return (-1);
}

int	ft_exist_file(char *file_name)
{
	int		fd;

	fd = open(file_name, O_RDONLY);
	if (fd == -1)
		return (-1);
	return (fd);
}
