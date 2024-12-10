/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/23 14:43:57 by jbofengo          #+#    #+#             */
/*   Updated: 2024/09/23 14:44:09 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_is_in_matrix(char **matrix, char *var)
{
	int	count;

	count = 0;
	while (matrix[count])
	{
		if (!ft_strcmp(matrix[count], var))
			return (count);
		count++;
	}
	return (-1);
}

void	ft_unset(t_cmd **cmd, char **unset_vars)
{
	char	**unset;
	char	*name;
	int		i;
	int		j;

	i = -1;
	j = 0;
	unset = (char **)malloc(sizeof(char **) * (ft_argc((*cmd)->env) + 1));
	if (!unset)
		return ;
	while ((*cmd)->env[++i])
	{
		name = ft_env_name((*cmd)->env[i]);
		if (name && ft_is_in_matrix(unset_vars, name) < 0)
			unset[j++] = ft_strdup((*cmd)->env[i]);
		if (name)
			free(name);
	}
	unset[j] = NULL;
	ft_free_matrix((*cmd)->env);
	(*cmd)->env = unset;
	(*cmd)->status = 0;
}
