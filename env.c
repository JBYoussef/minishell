/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 08:34:35 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/03 08:34:47 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_exist(char **vars, char *new)
{
	char	*var_value;
	char	*tmp_name;
	int		count;

	if (!new)
		return (NULL);
	var_value = NULL;
	count = -1;
	while (vars[++count])
	{
		tmp_name = ft_env_name(vars[count]);
		if (!ft_strcmp(tmp_name, new))
		{
			free(tmp_name);
			var_value = ft_var_value(vars[count]);
			break ;
		}
		free(tmp_name);
	}
	return (var_value);
}

void	ft_print_env_var(char **vars)
{
	char	*tmp_value;
	int		count;

	count = -1;
	while (vars[++count])
	{
		tmp_value = ft_var_value(vars[count]);
		if (tmp_value)
		{
			printf("%s\n", vars[count]);
			free(tmp_value);
		}
	}
}

char	**ft_sort_env_vars(char **vars)
{
	int		i;
	int		count;
	int		j;
	char	*temp;
	char	**new;

	i = -1;
	count = ft_argc(vars);
	new = ft_matrix_n_dup(vars, count);
	while (++i < count - 1)
	{
		j = i;
		while (++j < count)
		{
			if (ft_strcmp(new[i], new[j]) > 0)
			{
				temp = new[i];
				new[i] = new[j];
				new[j] = temp;
			}
		}
	}
	new[count] = NULL;
	return (new);
}

void	ft_print_declared_env_var(char **env)
{
	char	*tmp_var;
	char	**vars;
	int		count;

	count = -1;
	vars = ft_sort_env_vars(env);
	while (vars && vars[++count])
	{
		tmp_var = ft_env_name(vars[count]);
		if (!ft_strcmp(tmp_var, "_"))
		{
			free(tmp_var);
			continue ;
		}
		printf("declare -x %s", tmp_var);
		free(tmp_var);
		tmp_var = ft_var_value(vars[count]);
		if (tmp_var)
		{
			printf("=\"%s\"", tmp_var);
			free(tmp_var);
		}
		printf("\n");
	}
	ft_free_matrix(vars);
}

void	ft_env(char **vars, int condition)
{
	if (!condition)
		ft_print_env_var(vars);
	else
		ft_print_declared_env_var(vars);
}
