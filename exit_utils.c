/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 13:55:51 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/19 13:56:30 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_clean_exit(t_cmd **cmd, int exit_status)
{
	int	cmd_status;

	rl_clear_history();
	cmd_status = (*cmd)->status;
	ft_free_cmd_ptrs(&cmd, NULL);
	if (exit_status == 0)
		exit_status = cmd_status;
	exit(exit_status);
}

void	ft_advance_ptr_to_start(const char **str, int *sign)
{
	while (ft_is_space(**str))
		(*str)++;
	if (**str == '-' || **str == '+')
	{
		if (**str == '-')
			*sign = -1;
		(*str)++;
	}
	while (**str == '0')
		(*str)++;
}

int	ft_overflow_long_long(const char *str)
{
	const char	*start;
	int			sign;
	int			len;

	sign = 1;
	len = 0;
	ft_advance_ptr_to_start(&str, &sign);
	start = str;
	while (*str >= '0' && *str <= '9')
	{
		len++;
		str++;
	}
	if (len > 19)
		return (1);
	if (len == 19)
	{
		if (sign == 1 && ft_strncmp(start, "9223372036854775807", len) > 0)
			return (1);
		if (sign == -1 && ft_strncmp(start, "9223372036854775808", len) > 0)
			return (1);
	}
	return (0);
}
