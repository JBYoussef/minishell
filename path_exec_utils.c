/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_exec_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 11:56:01 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/15 11:56:11 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_handler_son(int signo)
{
	(void)signo;
	write(2, "\n", 1);
}

int	ft_is_path_format(char *name)
{
	if (!*name)
		return (0);
	if (*name == '/' || (*name == '.' && *(name + 1) == '/'))
		return (1);
	else if (name[ft_strlen(name) - 1] == '/')
		return (1);
	return (0);
}

int	ft_get_exit_status(int status)
{
	if (WIFSIGNALED(status))
		return (WTERMSIG(status) + 128);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (-1);
}

void	ft_signal_management(bool last_cmd, int son_on)
{
	if (son_on)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
	}
	else if (last_cmd)
	{
		signal(SIGINT, ft_handler_son);
		signal(SIGQUIT, ft_handler_son);
	}
	else
	{
		signal(SIGINT, SIG_IGN);
		signal(SIGQUIT, SIG_IGN);
	}
}

void	ft_creat_path(char **path, char *command)
{
	char	*exec;
	char	*tmp;
	int		count;

	count = 0;
	exec = ft_strjoin("/", command);
	if (!exec)
		return ;
	while (path[count])
	{
		tmp = ft_strjoin(path[count], exec);
		free(path[count]);
		path[count++] = tmp;
	}
	free(exec);
}
