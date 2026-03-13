/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 20:05:08 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/11 20:05:08 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <stdbool.h>
# include <dirent.h>
# include "../libft/includes/libft.h"

typedef enum e_token_type
{
	CMD = 1,
	REDIR_IN,
	REDIR_OUT,
	HERE_DOC,
	REDIR_OUT_TRUNC
}	t_token_type;

typedef struct s_token
{
	char				**str;
	t_token_type		type;
	struct s_token		*next;
	struct s_token		*prev;
	bool				is_processed;
}	t_token;

typedef struct s_stock_fd
{
	int	i;
	int	last;
	int	fd[2];
	int	stdin_backup;
}	t_stock_fd;

typedef struct s_pids
{
	pid_t	*pids;
	int		count;
	int		capacity;
}	t_pids;

typedef struct s_list
{
	char		**envp;
	int			nb_elem;
	int			last_exit;
	t_token		*first;
	t_stock_fd	*stock_fd;
	t_pids		*pids;
}	t_list;

typedef struct s_quote_state
{
	bool	is_single_quote;
	bool	is_double_quote;
}	t_quote_state;

typedef struct s_expand_context
{
	char			**envp;
	int				last_exit;
	t_quote_state	*state;
}	t_expand_context;

/* Global variables */
extern int	g_heredoc_interrupted;

/* Builtins */
int		pwd_cmd(void);
int		env_cmd(t_list *list);
int		exit_cmd(t_list *list, t_token *token);
int		flush_exit(t_token *token, int exit_code, int len);
int		cd_cmd(t_token *token, t_list *list);
int		echo_cmd(t_token *token, t_list *list);
int		export_cmd(t_list *list, t_token *token);
int		unset_cmd(t_list *list, t_token *token);
int		flush_err(t_token *token, int exit_code);
int		check_interrupt_hook(void);

/* Redirections */
void	init_stock_fd(t_list *list);
t_token	*skip_redirections(t_token *token);
int		redir_out_pipe(t_token *token);
int		redir_out_trunc_pipe(t_token *token);
int		write_heredoc_content_loop(char **input, int *fd, \
	t_list *list, t_token *token);
int		redir_in_pipe(t_token *token);
int		ft_redirect(t_list *list, t_token *token, int in_fork);
void	print_heredoc_warning(t_token *token);
int		apply_single_redirect(t_token *token, int in_fork);
void	execve_help(t_token *token, t_list *list);
int		without_fork(int last, t_token *token, t_list *list);
void	child_fd_help(t_stock_fd *stock);
char	*remove_quotes_heredoc(char *str);
int		here_doc_pipe(t_list *list, t_token *token);
int		check_heredocs(t_token *token);
char	*create_temp_filename(void);
int		write_heredoc_content(t_list *list, t_token *token, char *filename);
int		create_heredoc_fd(t_list *list, t_token *token);
void	handle_heredocs_only(t_list *list, t_token *token);
int		process_all_heredocs(t_list *list, t_token *start_token);
int		process_all_heredocs_in_pipeline(t_list *list, t_token *start_token);
int		cmd_left(t_token *token);
void	setup_child_pipe(t_list *list, t_stock_fd *stock, t_token *token);
int		child_pipe(t_stock_fd *stock, t_token *token, \
t_list *list, t_pids *pids);
void	setup_last_pipe_fork(t_list *list, int last, t_token *token);
void	last_pipe(int last, t_token *token, t_list *list);

/* PIDs management */
t_pids	*init_pids(int capacity);
void	add_pid(t_pids *pids, pid_t pid);
void	wait_all_processes(t_pids *pids, t_list *list);
void	free_pids(t_list *list);

/* Exec */
void	cmd_exec(t_list *list);
void	cmd_exec_help(t_list *list, t_token *token, t_stock_fd *stock);
char	*find_command_path(char *command, char **envp);
int		execve_pipex(t_list *list, t_token *token);
int		jhon_piper(char *first_input);
void	exec(t_list *list, char *input);
void	process_help(int *last_fd, t_list *list, t_token *token, int *ctrl_d);

/* Utils */
int		is_builtins(t_token *token);
int		exec_builtins(t_list *list, t_token *token, int in_fork);
char	**strdup_array(char **envp);
void	init_list(t_list *list, char **envp);
void	cleanup_readline(void);
void	setup_signals(void);
void	restore_signals(void);
void	ignore_signals(void);
void	heredoc_sigint_handler(int signo);
void	sigint_handler(int signo);
void	special_signal_handler(void);
int		cmd_count(char *str);
void	print_decoration(void);
void	free_all(t_list *list);
void	free_complete_list(t_list *list);
int		ft_arraylen(char **array);
void	ft_free_array(char **array);
bool	check_basic_input(char *input);

/* Parsing */
void	show_parsing(t_list *list);
int		parse_input(char *input, t_list *list);
int		parse_command(char *command, t_list *list);
// t_token	*create_token(char **src, int type);
// void	init_token(t_list *list, char **src);
void	create_token(char ***commands, t_list *list);
int		get_type(char **str);
char	*find_env_var(char *searched, char **envp, int last_exit);
char	*get_var_name(char *str, int start, int *end);
char	*process_variable(char *str, int *i, char **envp, int last_exit);
char	*handle_backslash_dollar(char **result, int *i);
char	*handle_regular_char(char c, char *result);
char	*handle_quoted_string(char *var, char **envp, int last_exit);
char	*expand_variable(char *var, char **envp, int last_exit);
char	*expand_str_hdoc(char *str, char **envp, int last_exit);
void	expander(t_list *list);
bool	move_redirect(char **command);
// int		parse_redirection(char *command, t_list *redirect_list);
char	*handle_dollar_expansion(char *str, int *i, char **envp, int last_exit);
char	*expand_string(char *str, char **envp, int last_exit);
int		*set_pipe_array(char ***triple_commands);
void	print_triple_list(char ***commands);
void	create_token_while(char ***commands, t_list *list, int i);

/* Parsing - Quotes */
bool	valid_quote(char *str);
char	**parse_quote(char *str);
char	**parse_quote_2(const char *str);
char	**handle_single_quote(const char *str, int *i, \
int *start, bool *cur_single_quote);
char	**handle_double_quote(const char *str, int *i, \
int *start, bool *cur_double_quote);
char	**ft_split_quotes(const char *str, int len);
char	*parse_single_token(const char *str, int *i);
char	*allocate_result_string(int len);
char	**allocate_result_array(void);
void	add_token_to_result(char **result, char *token);
char	*extract_substring(const char *str, int start, int end);
void	skip_whitespace(const char *str, int *i);

/* Parsing - Pipes */
char	**parse_pipes(char **commands);
void	free_triple_list(char ***commands);
char	***cut_pipes(char **commands);

/* Parsing - Redirections */
char	**copy_full_cmd(char **cmd);
char	**copy_cmd_before_redir(char **cmd, int redir_pos);
int		count_total_cmds(char ***str);
int		is_redirection(char *str);
char	***parse_redirection(char ***str, t_list *list);
int		process_single_command(char **cmd, char ***commands, int j, \
t_list *list);
int		find_redirection_in_token(char *token);
int		find_substr_at_start(char *str, char *substr);
void	extract_redir_parts(char *token, int redir_len, char **redir, \
char **file);
char	**create_redir_command(char *redir_op, char *filename);
char	**create_separated_redir(char **cmd, int redir_pos);
int		count_remaining_args(char **cmd, int start);
char	**copy_remaining_args(char **cmd, int start);
int		has_redirection_anywhere(char **cmd);
int		count_redirections_in_cmd(char **cmd);
int		count_total_cmds(char ***str);
int		is_redirection_token(char **cmd, int pos);
int		count_non_redir_args(char **cmd);
int		extract_redirections(char **cmd, char ***commands, int start_j);
char	**extract_clean_command(char **cmd);
int		process_separated_redirection(char **cmd, char ***commands, \
int cmd_index, int redir_pos);
int		process_token_redirection(char **cmd, char ***commands, \
int cmd_index, int token_pos);
int		validate_all_redirections(char ***str, t_list *list);
int		validate_single_command(char **cmd, t_list *list);
int		validate_separated_redirection(char **cmd, int pos, t_list *list);
int		validate_token_redirection(char *token, t_list *list);
void	print_syntax_error(void);
int		is_pipe_or_redirection(char *str);

void	merger(t_list *list);
int		main_loop(t_list *list);
char	*ft_strjoin_free(char *s1, char *s2);
void	toggle_quote_state(char c, bool *in_single, bool *in_double);
bool	is_quote_char(char c, bool in_single, bool in_double);
char	*allocate_result(char *str);
void	init_quote_state(bool *in_single, bool *in_double, int *i, int *j);
void	print_array(char **array);

#endif