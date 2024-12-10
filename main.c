/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/22 16:49:54 by jbofengo          #+#    #+#             */
/*   Updated: 2024/05/22 16:50:21 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **env)
{
	char	*input;

	(void)argv;
	if (argc != 1)
	{
		ft_fprintf(2, "minish: Too many parameters\n");
		return (1);
	}
	while (1)
	{
		input = ft_prompt(env);
		if (input)
		{
			if (*input)
				add_history(input);
			free(input);
		}
	}
	return (0);
}
