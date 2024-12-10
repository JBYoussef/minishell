/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 10:21:11 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/23 10:21:47 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_args_dir(char **tokens, char **new, int *count, int *iter)
{
	while (tokens[*count] && ft_strcmp(tokens[*count], "|"))
	{
		if (ft_is_separator(tokens[*count]))
		{
			if (tokens[*count + 1])
				(*count)++;
		}
		else
		{
			new[*iter] = ft_strdup(tokens[*count]);
			(*iter)++;
		}	
		(*count)++;
	}
}

void	ft_sep_dir(char **tokens, char **new, int *iter, int *index)
{
	while (tokens[index[0]] && index[0] < index[1])
	{
		if (ft_is_separator(tokens[index[0]]) > 1)
		{
			new[*iter] = ft_strdup(tokens[index[0]]);
			(*iter)++;
			index[0]++;
			if (tokens[index[0]])
			{
				new[*iter] = ft_strdup(tokens[index[0]]);
				(*iter)++;
			}
		}
		index[0]++;
	}
	if (tokens[index[1]] && !ft_strcmp(tokens[index[1]], "|"))
	{
		new[*iter] = ft_strdup(tokens[index[0]]);
		(*iter)++;
		index[0]++;
	}
}

char	**ft_order_tokens(char **token)
{
	char	**new_var;
	int		iter;
	int		old_end;
	int		index[2];

	new_var = (char **)malloc(sizeof(char *) * (ft_argc(token) + 1));
	if (!new_var)
		return (NULL);
	iter = 0;
	index[0] = 0;
	index[1] = 0;
	while (token[index[1]])
	{
		ft_args_dir(token, new_var, &index[0], &iter);
		old_end = index[1];
		index[1] = index[0];
		index[0] = old_end;
		ft_sep_dir(token, new_var, &iter, index);
	}
	new_var[iter] = NULL;
	return (new_var);
}

int	ft_wrong_sintax(char **tokens, int count)
{
	int	sep_type;
	int	next_sep;

	sep_type = ft_is_separator(tokens[count]);
	next_sep = ft_is_separator(tokens[count + 1]);
	if (!(sep_type == 1 && next_sep > 1) && (sep_type && next_sep))
	{
		ft_fprintf(2, "minish: syntax error near unexpected token `%s'\n",
			tokens[count + 1]);
		return (1);
	}
	else if (!tokens[count + 1] && sep_type > 1)
	{
		ft_fprintf(2, "minish: syntax error near unexpected token `newline'\n");
		return (1);
	}
	return (0);
}

int	ft_verif_sintax_token(char **tokens)
{
	int	count;

	if (ft_is_separator(*tokens) == 1)
	{
		ft_fprintf(2, "minish: syntax error near unexpected token `|'\n");
		return (1);
	}
	count = 0;
	while (tokens[count])
	{
		if (ft_wrong_sintax(tokens, count))
			return (1);
		count++;
	}
	return (0);
}
