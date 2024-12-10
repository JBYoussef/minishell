/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/01 12:03:53 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/23 08:46:36 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_change_status(int *status, bool change)
{
	static int	*status_ptr = NULL;

	if (change == 0)
	{
		status_ptr = status;
	}
	else if (change)
	{
		if (status_ptr)
			*status_ptr = 130;
	}
}

void	ft_handler(int signo)
{
	(void)signo;
	ft_change_status(NULL, 1);
	write (1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	ft_update_shell(t_cmd **cmd)
{
	char		*value;
	char		*tmp;
	static int	update;
	int			int_val;

	if (update)
		return ;
	tmp = ft_exist((*cmd)->env, "SHLVL");
	if (!tmp)
		return ;
	int_val = ft_atoi(tmp) + 1;
	free(tmp);
	value = ft_itoa(int_val);
	if (!value)
		return ;
	ft_update_env(cmd, "SHLVL=", value);
	free(value);
	update = 1;
}

void	ft_innit_and_process_cmd(int status, t_cmd *cmd, char **input)
{
	int	state;

	ft_update_shell(&cmd);
	cmd->status = status;
	cmd->node = NULL;
	cmd->ptr[1] = NULL;
	state = ft_process_input(input, &cmd);
	if (!state)
	{
		cmd->pipe_on = 0;
		cmd->last_cmd = 0;
		ft_exec(&cmd);
		ft_free_node(&cmd->node);
	}
	else if (cmd->status == 255)
	{
		ft_free_matrix(cmd->env);
		rl_clear_history();
		write(1, "exit\n", 5);
		exit(2);
	}
	else if (cmd->status != 130 && state != -3)
		cmd->status = 2;
}

char	*ft_prompt(char **environ)
{
	char			*input;
	static char		**env;
	static int		status;
	t_cmd			cmd;

	ft_change_status(&status, 0);
	signal(SIGINT, ft_handler);
	signal(SIGQUIT, SIG_IGN);
	input = readline("minishell$> ");
	if (!input)
	{
		if (env)
			ft_free_matrix(env);
		write(1, "exit\n", 5);
		rl_clear_history();
		exit(status);
	}
	if (!env)
		cmd.env = ft_matrix_n_dup(environ, ft_argc(environ));
	else
		cmd.env = env;
	ft_innit_and_process_cmd(status, &cmd, &input);
	env = cmd.env;
	status = cmd.status;
	return (input);
}
