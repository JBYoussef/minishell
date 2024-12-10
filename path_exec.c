/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/11 09:29:57 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/18 09:49:55 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_bin_command(char *path, char **paths, char **command, t_cmd **cmd)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (!pid)
	{
		rl_clear_history();
		ft_signal_management((*cmd)->last_cmd, 1);
		if (execve(path, command, (*cmd)->env) == -1)
		{
			ft_fprintf(2, "minish: %s\n", strerror(errno));
			exit(1);
		}
		exit(0);
	}
	else if (pid > 0)
	{
		ft_signal_management((*cmd)->last_cmd, 0);
		waitpid(pid, &status, 0);
		if (paths)
			ft_free_matrix(paths);
		return (ft_get_exit_status(status));
	}
	ft_fprintf(2, "minish: %s\n", strerror(errno));
	return (-1);
}

int	ft_execute_path_if_valid(char **path, char **command, t_cmd **cmd)
{
	int			status;
	int			count;
	struct stat	st;

	count = 0;
	status = -1;
	while (path[count])
	{
		if (stat(path[count], &st) == 0)
		{
			if (access(path[count], X_OK) >= 0)
				return (ft_bin_command(path[count], path, command, cmd));
			else
				status = 126;
		}
		count++;
	}
	return (status);
}

int	ft_handle_path_error(int status, char **command, char **path)
{
	if (status == 126)
		ft_fprintf(2, "minish: %s: Permission denied\n", *command);
	else
	{
		ft_fprintf(2, "%s: command not found\n", *command);
		status = 127;
	}
	ft_free_matrix(path);
	return (status);
}

int	ft_exec_relative_path(char **command, t_cmd **cmd)
{
	char		*dirs;
	char		**path;
	int			status;

	if (!**command)
		return (ft_handle_path_error(127, (char *[]){"''", NULL}, NULL));
	dirs = ft_exist((*cmd)->env, "PATH");
	if (!dirs)
	{
		ft_fprintf(2, "%s: command not found\n", *command);
		status = 127;
		return (status);
	}
	path = ft_split(dirs, ':');
	free(dirs);
	if (!path)
		return (-1);
	ft_creat_path(path, *command);
	status = ft_execute_path_if_valid(path, command, cmd);
	if (status != -1)
		return (status);
	return (ft_handle_path_error(status, command, path));
}

void	ft_exec_path(char **command, t_cmd **cmd)
{
	int			status;
	struct stat	st;

	status = 126;
	if (ft_is_path_format(*command) && !stat(*command, &st)
		&& S_ISDIR(st.st_mode))
		ft_fprintf(2, "minish: %s: Is a directory\n", *command);
	else if (ft_is_path_format(*command))
	{
		if (stat(*command, &st) == 0)
		{
			if (access(*command, X_OK) >= 0)
				status = ft_bin_command(*command, NULL, command, cmd);
			else if (access(*command, X_OK) < 0 && S_ISREG(st.st_mode))
				ft_fprintf(2, "minish: %s: Permission denied\n", *command);
		}
		else
		{
			status = 127;
			ft_fprintf(2, "minish: %s: No such file or directory\n", *command);
		}
	}
	else
		status = ft_exec_relative_path(command, cmd);
	(*cmd)->status = status;
}
