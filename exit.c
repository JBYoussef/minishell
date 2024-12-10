/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mpascoal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 08:42:23 by mpascoal          #+#    #+#             */
/*   Updated: 2024/11/18 10:42:19 by mpascoal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

long long	ft_atoi_dlong(const char *nptr)
{
	int			count;
	long long	numb;
	int			low;

	count = 0;
	low = 1;
	numb = 0;
	while ((nptr[count] >= 9 && nptr[count] <= 13) || (nptr[count] == 32))
		count++;
	if (nptr[count] == '+' || nptr[count] == '-')
	{
		if (nptr[count] == '-')
			low = -1;
		count++;
	}
	while (nptr[count] >= '0' && nptr[count] <= '9')
	{
		numb = (10 * numb) + (nptr[count] - 48);
		count++;
	}
	return (numb * low);
}

int	ft_unic_number(char *str)
{
	long long	value;

	value = ft_atoi_dlong(str);
	if (value > 255 || value < 0)
	{
		value = value % 256;
	}
	return ((unsigned char)value);
}

int	ft_see_string(char *str)
{
	int	i;

	i = 0;
	while (ft_is_space(str[i]))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i + 1] != '\0')
			i++;
	}
	while (str[i] != '\0')
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

int	ft_validate_input(char **first_param)
{
	int	size;
	int	is_num;
	int	is_longer;

	is_num = ft_see_string(*first_param);
	size = ft_argc(first_param);
	if (size > 1 && is_num)
	{
		ft_fprintf(2, "minish: exit: too many arguments\n");
		return (-1);
	}
	if (is_num)
		is_longer = ft_overflow_long_long(*first_param);
	if ((size && is_num == 0) || is_longer)
	{
		ft_fprintf(2, "minish: exit: %s: numeric argument required\n",
			*first_param);
		return (2);
	}
	return (ft_unic_number(*first_param));
}

void	ft_command_exit(char **params, t_cmd **cmd)
{
	int	exit_status;

	exit_status = 0;
	write(1, "exit\n", 5);
	if (!params || !*params)
	{
		ft_clean_exit(cmd, 0);
	}
	exit_status = ft_validate_input(params);
	if (exit_status == -1)
	{
		(*cmd)->status = 1;
		return ;
	}
	ft_clean_exit(cmd, exit_status);
}
