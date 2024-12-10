/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 08:20:22 by jbofengo          #+#    #+#             */
/*   Updated: 2024/10/03 08:21:22 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/wait.h>
# include <errno.h>
# include <stdio.h>
# include <fcntl.h>
# include <sys/stat.h>
# include <signal.h>
# include <stdbool.h>

//struct of each cmd line before or after pipe
typedef struct s_cmd_node
{
	char				**command;
	char				**redirects;
	int					file_stdout;
	int					file_stdin;
	char				*file_error;
	bool				sig_stop;
	struct s_cmd_node	*prev;
	struct s_cmd_node	*next;
}	t_cmd_node;

//struct of command 
typedef struct s_cmd
{
	char		**env;
	void		*ptr[2];
	t_cmd_node	*node;
	bool		pipe_on;
	bool		last_cmd;
	int			pipe_fd[2];
	int			status;
}	t_cmd;

//Tokens Functions

char	**ft_tokenize(char *input);

char	*ft_process_sep(char **input);

char	*ft_process_token(char **input, char *quote);

char	*ft_process_single_quote(char **token, char **end, char **new);

//Expansion $ tokens

void	ft_remove_quotes(char ***matrix);

void	ft_meta_conversion(char **tokens, t_cmd **cmd);

char	*ft_meta_token(char *token, t_cmd **cmd);

//Validation Tokens

int		ft_verif_sintax_token(char **tokens);

int		ft_token_verif(char input);

//Ordenation Tokens

char	**ft_order_tokens(char **tokens);

//Tokens helpers

void	ft_free_matrix(char **matrix);

char	*ft_strjoin_free(char **str1, char **str2, char who);

char	*ft_strchrs(const char *s, char *ch);

int		ft_error_token(char *info, char **tokens);

int		ft_is_space(char c);

int		ft_is_sep(char c);

//Environement Functions

void	ft_export(t_cmd **cmd, char **new_env);

void	ft_update_env(t_cmd **cmd, char *key, char *value);

char	*ft_env_name(char *var);

char	*ft_var_value(char *var);

int		ft_is_valid_var_name(const char *var_name);

int		ft_verif_char(char *verif, char *invalid);

int		ft_find_var(char **env, char *var_name);

int		ft_token(char *input);

void	ft_env(char **vars, int condition);

void	ft_unset(t_cmd **cmd, char **unset);

//Execution commands Functions

void	ft_exec(t_cmd **cmd);

void	ft_manage_cmd_line(t_cmd **cmd);

void	ft_pipeline(t_cmd **cmd);

void	ft_free_node(t_cmd_node **node);

void	ft_command(t_cmd **cmd);

void	ft_change_input(t_cmd **cmd, char *new_value);

int		ft_process_input(char **input, t_cmd **cmd);

int		ft_get_heredocs(t_cmd **cmd, char **tokens);

//Path commands executions

void	ft_cd(char **path, t_cmd **cmd);

void	ft_exec_path(char **command, t_cmd **cmd);

void	ft_creat_path(char **path, char *command);

void	ft_signal_management(bool last_cmd, int son_on);

char	*ft_pwd(void);

int		ft_is_path_format(char *name);

int		ft_get_exit_status(int status);

//Redirections functions

void	ft_exec_with_redirections(t_cmd **cmd);

void	ft_handle_redirections(t_cmd **cmd);

void	ft_expand_heredocs(char **redirects, t_cmd **cmd);

char	*ft_expand_heredoc(char *token, t_cmd **cmd);

char	*ft_process_heredoc_input(char *eof, t_cmd **cmd);

int		ft_heredoc(char *eof, t_cmd **cmd);

int		ft_exist_file(char *file_name);

int		ft_create_file(char *file_name, char *type);

//Execution commands Utils functions

void	ft_env_commands(t_cmd **cmd, char **cmd_line, int *done);

void	ft_other_commands(t_cmd **cmd, char **cmd_line, int *done);

void	ft_command_exit(char **params, t_cmd **cmd);

void	ft_echo(char **str, t_cmd **cmd);

void	ft_free_cmd_ptrs(t_cmd ***cmd, char **file_name);

void	ft_manage_ptrs(void *var, char clean);

void	ft_exec_with_input(t_cmd **cmd);

char	**ft_matrix_n_dup(char **tokens, int n);

int		ft_find_separator(char **cmd_line, int sep);

int		ft_find_sep(char **cmd_line);

int		ft_is_separator(char *str);

int		ft_argc(char **matrix);

//Utils functions

void	ft_clean_exit(t_cmd **cmd, int exit_status);

void	ft_handler_son(int signo);

void	ft_handle_sigpipe(int signo);

void	ft_handler_heredoc(int signo);

void	*ft_error(char *inf);

char	*ft_prompt(char **environ);

char	*ft_exist(char **vars, char *new);

char	*ft_strndup(char *str, size_t n);

int		ft_heredoc_pipe(int fd, char *st_line);

int		ft_pipe_complete(char ***token, char **input, t_cmd **cmd);

int		ft_strcspn(char *str, unsigned char target);

int		ft_overflow_long_long(const char *str);

int		ft_strcmp(const char *s1, const char *s2);

#endif
