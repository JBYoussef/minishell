/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_helpers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/10 08:45:21 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/10 08:45:32 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_find_var(char **env, char *var_name)
{
	char	*current_name;
	int		pos;

	pos = -1;
	while (env[++pos])
	{
		current_name = ft_env_name(env[pos]);
		if (!ft_strcmp(current_name, var_name))
		{
			free(current_name);
			return (pos);
		}
		free(current_name);
	}
	return (-1);
}

int	ft_verif_char(char *verif, char *invalid)
{
	int	x;
	int	y;

	x = 0;
	while (verif[x])
	{
		y = 0;
		while (invalid[y])
		{
			if (verif[x] == invalid[y])
				return (x);
			y++;
		}
		x++;
	}
	return (-1);
}

int	ft_is_valid_var_name(const char *var_name)
{
	int		i;

	if (!var_name || !*var_name)
		return (0);
	if (!ft_isalpha(var_name[0]) && var_name[0] != '_')
		return (0);
	i = 1;
	while (var_name[i])
	{
		if (!ft_isalnum(var_name[i]) && var_name[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

char	*ft_env_name(char *var)
{
	char	*name;
	char	*tmp;

	tmp = ft_strchr(var, '=');
	if (!tmp)
		tmp = ft_strchr(var, '\0');
	name = ft_strndup(var, tmp - var);
	return (name);
}

char	*ft_var_value(char *var)
{
	char	*value;
	char	*tmp;

	tmp = ft_strchr(var, '=');
	if (!tmp)
		return (NULL);
	value = ft_strdup(tmp + 1);
	return (value);
}
