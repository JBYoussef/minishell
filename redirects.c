/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirects.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 11:59:31 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/08 11:59:42 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_create_file(char *file_name, char *type)
{
	int	fd;

	if (!ft_strcmp(type, ">"))
	{
		fd = open(file_name, O_RDWR | O_CREAT | O_TRUNC, 0755);
		if (fd > 0)
			write(fd, NULL, 0);
	}
	else
		fd = open(file_name, O_RDWR | O_CREAT | O_APPEND, 0755);
	if (fd == -1)
	{
		ft_fprintf(2, "minish: %s\n", strerror(errno));
		return (-1);
	}
	return (fd);
}

void	ft_exec_with_redirections(t_cmd **cmd)
{
	int	saved_fd;
	int	fd;

	fd = (*cmd)->node->file_stdout;
	if (!(*cmd)->node->command)
	{
		close(fd);
		return ;
	}
	saved_fd = dup(STDOUT_FILENO);
	dup2(fd, STDOUT_FILENO);
	if ((*cmd)->node->file_stdin > 0)
	{
		ft_exec_with_input(cmd);
	}
	else
	{
		ft_command(cmd);
	}
	dup2(saved_fd, STDOUT_FILENO);
	close(saved_fd);
	close(fd);
}

int	ft_out_redirect(int *out_fd, int *in_fd, char **redirects, t_cmd **cmd)
{
	int	sep_type;

	sep_type = ft_is_separator(*redirects);
	if (sep_type != 2)
		return (0);
	if (*out_fd > 0)
		close(*out_fd);
	*out_fd = ft_create_file(*(redirects + 1), *redirects);
	if (*out_fd == -1)
	{
		if (*in_fd > 0)
		{
			close(*in_fd);
			*in_fd = -1;
		}
		(*cmd)->node->file_stdout = -1;
		(*cmd)->status = 1;
		*out_fd = -1;
		return (-1);
	}
	return (0);
}

int	ft_in_redirect(int *in_fd, int *out_fd, char **redirects, t_cmd **cmd)
{
	if (ft_strcmp(*redirects, "<"))
		return (0);
	if (*in_fd > 0)
		close(*in_fd);
	*in_fd = ft_exist_file(*(redirects + 1));
	if (*in_fd == -1)
	{
		if (*out_fd > 0)
			close(*out_fd);
		if ((*cmd)->node->file_stdin > 0)
			close((*cmd)->node->file_stdin);
		(*cmd)->node->file_error = ft_strdup(*(redirects + 1));
		return (-1);
	}
	return (0);
}

void	ft_handle_redirections(t_cmd **cmd)
{
	int		out_fd;
	int		in_fd;
	char	**redirects;

	redirects = (*cmd)->node->redirects;
	out_fd = 0;
	in_fd = 0;
	while (*redirects)
	{
		if (ft_out_redirect(&out_fd, &in_fd, redirects, cmd) == -1)
			return ;
		if (ft_in_redirect(&in_fd, &out_fd, redirects, cmd) == -1)
			return ;
		redirects += 2;
	}
	if ((*cmd)->node->file_stdin > 0)
	{
		if (in_fd > 0)
			close(in_fd);
	}
	else
		(*cmd)->node->file_stdin = in_fd;
	(*cmd)->node->file_stdout = out_fd;
}
