/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpascoal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 08:41:55 by mpascoal          #+#    #+#             */
/*   Updated: 2024/11/18 10:41:19 by mpascoal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_pwd(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		ft_fprintf(2, "Current path not found...\n");
		return (NULL);
	}
	return (cwd);
}

void	ft_update_env(t_cmd **cmd, char *key, char *value)
{
	char	*new_env;
	int		old_status;

	if (!key || !value)
		return ;
	new_env = ft_strjoin(key, value);
	if (!new_env)
		return ;
	old_status = (*cmd)->status;
	ft_export(cmd, (char *[]){new_env, NULL});
	free(new_env);
	(*cmd)->status = old_status;
}

void	ft_target_directory(t_cmd **cmd, char *target)
{
	char	*old_pwd;

	old_pwd = ft_pwd();
	if (!old_pwd)
	{
		(*cmd)->status = 1;
		return ;
	}
	if (chdir(target))
	{
		ft_fprintf(2, "minish: cd: %s: %s\n", target, strerror(errno));
		free(old_pwd);
		(*cmd)->status = 1;
		return ;
	}
	ft_update_env(cmd, "OLDPWD=", old_pwd);
	free(old_pwd);
	old_pwd = ft_pwd();
	if (old_pwd)
	{
		ft_update_env(cmd, "PWD=", old_pwd);
		free(old_pwd);
	}
}

void	ft_cd(char **path, t_cmd **cmd)
{
	if (!path || !*path)
	{
		ft_fprintf(2, "minish: cd: too few arguments\n");
		(*cmd)->status = 1;
		return ;
	}
	if (*path && path[1])
	{
		ft_fprintf(2, "minish: cd: too many arguments\n");
		(*cmd)->status = 1;
		return ;
	}
	ft_target_directory(cmd, *path);
}
