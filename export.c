/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/23 09:56:19 by jbofengo          #+#    #+#             */
/*   Updated: 2024/12/09 11:04:23 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_removed(char *str, char **removed)
{
	char	*find;
	char	*tmp;
	char	quote;

	while (*str)
	{
		find = ft_strchrs(str, "\"'");
		if (!find)
			find = str + ft_strlen(str);
		tmp = ft_strndup(str, find - str);
		*removed = ft_strjoin_free(removed, &tmp, 3);
		if (*find == '\0')
			break ;
		quote = *find;
		str = find + 1;
		find = ft_strchr(str, quote);
		if (!find)
			find = str + ft_strlen(str);
		tmp = ft_strndup(str, find - str);
		*removed = ft_strjoin_free(removed, &tmp, 3);
		str = find;
		if (*str)
			str++;
	}
}

void	ft_remove_quotes(char ***matrix)
{
	char	*removed;
	int		count;

	count = -1;
	while (matrix[0][++count])
	{
		removed = NULL;
		ft_removed(matrix[0][count], &removed);
		free(matrix[0][count]);
		matrix[0][count] = removed;
	}
}

char	**ft_push_env(t_cmd **cmd, char *new_var)
{
	char	**new_env;
	int		count;

	new_env = (char **)malloc(sizeof(char *) * (ft_argc((*cmd)->env) + 2));
	if (!new_env)
	{
		ft_fprintf(2, "%s\n", strerror(errno));
		(*cmd)->status = 1;
		return (NULL);
	}
	count = 0;
	while ((*cmd)->env[count])
	{
		new_env[count] = ft_strdup((*cmd)->env[count]);
		count++;
	}
	new_env[count] = ft_strdup(new_var);
	new_env[count + 1] = NULL;
	return (new_env);
}

int	ft_process_env_name(char **env_name, char **new_env, int *count,
	t_cmd **cmd)
{
	char	*tmp_var;
	int		pos;

	if (!ft_is_valid_var_name(*env_name))
	{
		free(*env_name);
		ft_fprintf(2, "minish: export: `%s': not a valid identifier\n",
			new_env[*count]);
		(*cmd)->status = 1;
		return (-1);
	}
	pos = ft_find_var((*cmd)->env, *env_name);
	if (pos >= 0)
	{
		tmp_var = ft_var_value(new_env[*count]);
		if (tmp_var)
		{
			free((*cmd)->env[pos]);
			(*cmd)->env[pos] = ft_strdup(new_env[*count]);
			free(tmp_var);
		}
		return (1);
	}
	return (0);
}

void	ft_export(t_cmd **cmd, char **new_env)
{
	char	*tmp_name;
	char	**export;
	int		result;
	int		count;

	count = -1;
	(*cmd)->status = 0;
	while (new_env[++count])
	{
		tmp_name = ft_env_name(new_env[count]);
		result = ft_process_env_name(&tmp_name, new_env, &count, cmd);
		if (result == -1)
			continue ;
		else if (!result)
		{
			export = ft_push_env(cmd, new_env[count]);
			ft_free_matrix((*cmd)->env);
			(*cmd)->env = export;
			if (!export)
				return ;
		}
		free(tmp_name);
	}
}
