NAME = minishell
CC = cc
C_FLAGS = -Wall -Wextra -Werror
SRCS = main.c \
       input.c \
       ast.c \
       token_1.c \
       token_2.c \
       token_3.c \
       token_helpers_1.c \
       token_helpers_2.c \
       token_helpers_3.c \
       exec.c \
       exec_helpers.c \
       exec_helpers_2.c \
       path_exec.c \
       path_exec_utils.c \
       cd.c \
       echo.c \
       pipe.c \
       pipe_utils.c \
       pipe_utils_2.c \
       redirects.c \
       read_content.c \
       export.c \
       export_helpers.c \
       env.c \
       unset.c \
       heredoc_exec.c \
       heredoc_helpers.c \
       heredoc_helpers_2.c \
       exit.c \
       exit_utils.c \
       ./libft/ft_itoa.c \
       ./libft/ft_atoi.c \
       ./libft/ft_calloc.c \
       ./libft/ft_strncmp.c \
       ./libft/ft_bzero.c \
       ./libft/ft_memset.c \
       ./libft/ft_strjoin.c \
       ./libft/ft_strdup.c \
       ./libft/ft_memcpy.c \
       ./libft/ft_lstnew.c \
       ./libft/ft_strchr.c \
       ./libft/ft_strlen.c \
       ./libft/ft_split.c \
       ./libft/ft_isalnum.c \
       ./libft/ft_isdigit.c \
       ./libft/ft_isalpha.c \
       ./libft/ft_putstr_fd.c \
       ./libft/ft_putchar_fd.c \
       ./libft/get_next_line/get_next_line.c \
       ./libft/ft_printf/ft_printf.c \
       ./libft/ft_printf/print_utils.c \
       ./libft/ft_printf/print_functions.c \
       ./libft/ft_printf/print_functions2.c \

OBJ = $(SRCS:.c=.o)

%.o:	%.c
	$(CC) $(C_FLAGS) -c $< -o $@

all:	$(NAME)

$(NAME): $(OBJ)
	$(CC) $(C_FLAGS) $(OBJ) -o $(NAME) -lreadline

clean:
	rm -f $(OBJ)

fclean: clean 
	rm -f $(NAME)

re: fclean all
