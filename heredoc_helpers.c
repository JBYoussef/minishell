/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 10:34:25 by jbofengo          #+#    #+#             */
/*   Updated: 2024/11/15 10:34:39 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_cmd_ptrs(t_cmd ***cmd, char **file_name)
{
	if (file_name && *file_name)
	{
		free(*file_name);
		*file_name = NULL;
	}
	if (cmd && *cmd && **cmd)
	{
		if ((**cmd)->ptr[1] != NULL)
			free(*(char **)(**cmd)->ptr[1]);
		ft_free_matrix((**cmd)->env);
		(**cmd)->env = NULL;
		if ((**cmd)->node)
		{
			while ((**cmd)->node->prev)
				(**cmd)->node = (**cmd)->node->prev;
			ft_free_node(&(**cmd)->node);
		}
		**cmd = NULL;
	}
}

void	ft_manage_ptrs(void *var, char clean)
{
	static char		**buffer = NULL;
	static char		**file_name = NULL;
	static t_cmd	**cmd = NULL;

	if (clean == 0 || clean == 4)
	{
		ft_free_matrix(*(char ***)(*cmd)->ptr[0]);
		ft_free_cmd_ptrs(&cmd, file_name);
		rl_clear_history();
		if (clean == 0 && buffer)
			free(*buffer);
	}
	else if (clean == 1)
		buffer = (char **)var;
	else if (clean == 2)
		file_name = (char **)var;
	else if (clean == 3)
		cmd = (t_cmd **)var;
	else if (clean == -1)
	{
		rl_clear_history();
		ft_free_matrix(*(char ***)(*cmd)->ptr[0]);
		ft_free_matrix((*cmd)->env);
		free(*buffer);
	}
}

char	*ft_expand(char **token, t_cmd **cmd)
{
	char	*meta;
	char	*value;
	char	*end;

	(*token)++;
	if (**token == '?')
	{
		value = ft_itoa((*cmd)->status);
		end = *token + 1;
	}
	else
	{
		end = ft_strchrs(*token, " !\t\"#$%&'()*+,=-./:;<>?@[\\]^`¨´{|}~\n");
		if (!end)
			end = *token + ft_strlen(*token);
		meta = ft_strndup(*token, end - *token);
		value = ft_exist((*cmd)->env, meta);
		free(meta);
	}
	*token = end;
	return (value);
}

char	*ft_expand_heredoc(char *token, t_cmd **cmd)
{
	char	*meta;
	char	*new;
	int		len;

	new = NULL;
	while (*token)
	{
		if (*token == '$' && (ft_isalpha(*(token + 1))
				|| *(token + 1) == '_' || *(token + 1) == '?'))
		{
			meta = ft_expand(&token, cmd);
			new = ft_strjoin_free(&new, &meta, 3);
		}
		else
		{
			len = ft_strcspn(token, '$');
			if (len == 0)
				len = ft_strcspn(token + 1, '$') + 1;
			new = ft_strjoin_free(&new, (char *[]){ft_strndup(token,
						len), NULL}, 3);
			token += len;
		}
	}
	return (new);
}

char	*ft_process_heredoc_input(char *eof, t_cmd **cmd)
{
	char	*input;
	char	*expand;

	input = readline("> ");
	if (!input)
	{
		ft_fprintf(2, "minish: warning: here-document");
		ft_fprintf(2, " delimited by end-of-file (wanted `%s')\n", eof);
		return (NULL);
	}
	expand = ft_expand_heredoc(input, cmd);
	if (!expand)
		expand = ft_strdup("\0");
	if (!ft_strcmp(expand, eof))
	{
		free(expand);
		free(input);
		return (NULL);
	}
	free(input);
	ft_manage_ptrs(&expand, 1);
	return (expand);
}
