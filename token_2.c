/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/04 14:49:26 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/04 14:49:37 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_process_env_vars(char **token, char **new, t_cmd **cmd)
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
			end = ft_strchr(*token, '\0');
		meta = ft_strndup(*token, end - *token);
		value = ft_exist((*cmd)->env, meta);
		free(meta);
	}
	if (value)
		*new = ft_strjoin_free(new, &value, 3);
	*token = end;
}

void	ft_handle_dolar_sign(char **token, char quote, char **new, t_cmd **cmd)
{
	char	next;
	char	*end;

	next = *(*token + 1);
	if (quote != '\'' && (ft_isalpha(next) || next == '_' || next == '?'))
		ft_process_env_vars(token, new, cmd);
	else if (!quote && (next == '\'' || next == '"'))
		(*token)++;
	else if (next && next != ' ')
	{
		*token += 2;
		end = *token;
		while (*end == '$')
			end++;
		*new = ft_strjoin_free(new, (char *[]){ft_strndup(*token, end - *token),
				NULL}, 3);
		*token = end;
	}
	else
	{
		*new = ft_strjoin_free(new, (char *[]){"$", NULL}, 1);
		(*token)++;
	}
}

void	ft_handle_quotes(char *quote, char **new, char **token)
{
	if (*quote)
		*quote = 0;
	else
		*quote = **token;
	*new = ft_strjoin_free(new, (char *[]){(char []){**token, '\0'}, NULL}, 1);
	(*token)++;
}

void	ft_handle_literal(char **token, char **new, char quote)
{
	char	*meta;
	char	*end;

	if (quote == '\'')
		end = ft_strchr(*token, '\'');
	else if (quote == '"')
		end = ft_strchrs(*token, "\"$");
	else
		end = ft_strchrs(*token, "\"$'");
	if (!end)
		end = *token + ft_strlen(*token);
	meta = ft_strndup(*token, end - *token);
	*new = ft_strjoin_free(new, &meta, 3);
	*token = end;
}

char	*ft_meta_token(char *token, t_cmd **cmd)
{
	char	*new;
	char	quote;

	quote = 0;
	new = NULL;
	while (*token)
	{
		ft_handle_literal(&token, &new, quote);
		if (*token == '\0')
			break ;
		else if (*token == '$')
			ft_handle_dolar_sign(&token, quote, &new, cmd);
		else if (*token == '"' || *token == '\'')
			ft_handle_quotes(&quote, &new, &token);
	}
	return (new);
}
