/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_input.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 10:11:56 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/15 10:12:08 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_env_commands(t_cmd **cmd, char **cmd_line, int *done)
{
	if (!ft_strcmp(*cmd_line, "export") && *(cmd_line + 1))
		ft_export(cmd, cmd_line + 1);
	else if (!ft_strcmp(*cmd_line, "export") && !*(cmd_line + 1))
		ft_env((*cmd)->env, 1);
	else if (!ft_strcmp(*cmd_line, "env"))
	{
		(*cmd)->status = 0;
		if (*(cmd_line + 1))
		{
			ft_fprintf(2, "minish: env: too many arguments\n");
			(*cmd)->status = 1;
		}
		else
			ft_env((*cmd)->env, 0);
	}
	else if (!ft_strcmp(*cmd_line, "unset"))
		ft_unset(cmd, cmd_line + 1);
	else
		*done = 1;
}

void	ft_other_commands(t_cmd **cmd, char **cmd_line, int *done)
{
	char	*pwd;

	if (!ft_strcmp(*cmd_line, "cd"))
		ft_cd(cmd_line + 1, cmd);
	else if (!ft_strcmp(*cmd_line, "echo"))
		ft_echo(cmd_line, cmd);
	else if (!ft_strcmp(*cmd_line, "exit"))
		ft_command_exit(cmd_line + 1, cmd);
	else if (!ft_strcmp(*cmd_line, "pwd"))
	{
		pwd = ft_pwd();
		ft_fprintf(1, "%s\n", pwd);
		free(pwd);
	}
	else
		*done = 1;
}

void	ft_exec_with_input(t_cmd **cmd)
{
	int	old_stdin;

	old_stdin = dup(STDIN_FILENO);
	if (old_stdin == -1)
	{
		ft_fprintf(2, "Error: dup() failed\n");
		return ;
	}
	if (dup2((*cmd)->node->file_stdin, STDIN_FILENO) == -1)
	{
		ft_fprintf(2, "Error: dup2() to STDIN failed\n");
		close(old_stdin);
		return ;
	}
	ft_command(cmd);
	if (dup2(old_stdin, STDIN_FILENO) == -1)
		ft_fprintf(2, "Error: dup2() restore failed\n");
	close(old_stdin);
	close((*cmd)->node->file_stdin);
}
