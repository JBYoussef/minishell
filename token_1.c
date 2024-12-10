/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 08:19:49 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/03 08:20:03 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_sep_token(char **input)
{
	char	*token;
	char	quote;

	quote = 0;
	token = NULL;
	if (ft_is_sep(**input))
	{
		token = ft_process_sep(input);
	}
	else
	{
		token = ft_process_token(input, &quote);
		if (quote)
		{
			ft_fprintf(2, "\033[1;31mminish: Unclosed quotes, stop!\033[0m\n");
			if (token)
				free(token);
			return (NULL);
		}
	}
	return (token);
}

char	*ft_get_next_token(char **input, char **matrix, int count)
{
	char	*token;

	while (ft_is_space(**input))
		(*input)++;
	if (!**input)
		return ("\0");
	token = ft_sep_token(input);
	if (!token)
	{
		matrix[count] = NULL;
		ft_free_matrix(matrix);
		return (NULL);
	}
	return (token);
}

int	ft_count_tokens(char *input)
{
	char	*token;
	int		count;

	count = 0;
	while (*input)
	{
		while (ft_is_space(*input))
			input++;
		if (!*input)
			break ;
		token = ft_sep_token(&input);
		if (!token)
			return (-1);
		count++;
		free(token);
	}
	return (count);
}

char	**ft_tokenize(char *input)
{
	char	*token;
	char	**matrix;
	int		count;

	count = ft_count_tokens(input);
	if (count < 0)
		return (NULL);
	matrix = (char **)malloc(sizeof(char *) * (count + 1));
	if (!matrix)
		return (ft_error("Allocation of tokens matrix failed\n"));
	count = 0;
	while (*input)
	{
		token = ft_get_next_token(&input, matrix, count);
		if (!token)
			return (NULL);
		else if (!*token)
			break ;
		matrix[count++] = token;
	}
	matrix[count] = NULL;
	return (matrix);
}
