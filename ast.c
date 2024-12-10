/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/25 16:11:08 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/25 16:11:11 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_matrix(char **matrix)
{
	int	count;

	if (!matrix)
		return ;
	count = 0;
	while (matrix[count])
	{
		free(matrix[count]);
		count++;
	}
	free(matrix);
}

char	**ft_matrix_n_dup(char **tokens, int n)
{
	char	**new;
	int		count;

	new = (char **)malloc(sizeof(char *) * (n + 1));
	if (!new)
	{
		ft_fprintf(2, "Allocation of memory failed\n");
		return (NULL);
	}
	count = 0;
	while (tokens[count] && count < n)
	{
		new[count] = ft_strdup(tokens[count]);
		count++;
	}
	new[count] = NULL;
	return (new);
}

void	ft_expand_command(t_cmd **cmd)
{
	char	**aux;

	while ((*cmd)->node->prev)
		(*cmd)->node = (*cmd)->node->prev;
	while ((*cmd)->node)
	{
		aux = (*cmd)->node->command;
		if (aux)
			ft_remove_quotes(&aux);
		aux = (*cmd)->node->redirects;
		if (aux)
			ft_remove_quotes(&aux);
		if ((*cmd)->node->next)
			(*cmd)->node = (*cmd)->node->next;
		else
			break ;
	}
}

int	ft_process_heredocs(t_cmd **cmd, char ***tokens, char **input)
{
	char	**tmp;

	tmp = ft_order_tokens(*tokens);
	if (!tmp)
		return (ft_error_token("Tokens ordenation failed\n", *tokens));
	(*cmd)->ptr[0] = &tmp;
	ft_free_matrix(*tokens);
	*tokens = tmp;
	if (ft_get_heredocs(cmd, *tokens))
		return (ft_error_token("cmd_node allocation failed\n", *tokens));
	ft_expand_command(cmd);
	ft_free_matrix(*tokens);
	(*cmd)->ptr[0] = input;
	return (0);
}

int	ft_process_input(char **input, t_cmd **cmd)
{
	char	**tokens;
	char	*expand;

	if (!**input)
		return (-1);
	expand = ft_meta_token(*input, cmd);
	tokens = ft_tokenize(expand);
	free(expand);
	if (!tokens || !*tokens)
	{
		if (tokens)
		{
			(*cmd)->status = 0;
			return (ft_error_token("", tokens) - 2);
		}
		return (-1);
	}
	if (ft_verif_sintax_token(tokens))
		return (ft_error_token("", tokens));
	(*cmd)->ptr[0] = &tokens;
	if (ft_pipe_complete(&tokens, input, cmd))
		return (ft_error_token("", tokens));
	if (ft_verif_sintax_token(tokens))
		return (ft_error_token("", tokens));
	return (ft_process_heredocs(cmd, &tokens, input));
}
