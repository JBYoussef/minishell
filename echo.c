/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpascoal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 16:35:12 by mpascoal          #+#    #+#             */
/*   Updated: 2024/11/18 10:41:43 by mpascoal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_echo_util(char **str)
{
	int	i;
	int	j;

	i = 1;
	while (str[i])
	{
		if (str[i][0] == '-' && str[i][1] == 'n')
		{
			j = 1;
			while (str[i][j] == 'n')
				j++;
			if (str[i][j] != '\0')
				break ;
			i++;
		}
		else
			break ;
	}
	return (i);
}

void	ft_echo(char **str, t_cmd **cmd)
{
	int	count;
	int	flag;

	count = ft_echo_util(str);
	if (count != 1)
		flag = 1;
	else
		flag = 0;
	while (str[count])
	{
		write(1, str[count], ft_strlen(str[count]));
		if (str[count + 1])
			write(1, " ", 1);
		count++;
	}
	if (flag == 0)
		write(1, "\n", 1);
	(*cmd)->status = 0;
}
