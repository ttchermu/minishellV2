/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 14:02:05 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/03 12:16:42 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	redir_out_pipe(t_token *token)
{
	int	outfile;

	outfile = open(token->str[1],
			O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (outfile < 0)
		return (flush_err(token, 1));
	dup2(outfile, STDOUT_FILENO);
	close(outfile);
	return (0);
}

int	redir_out_trunc_pipe(t_token *token)
{
	int	outfile;

	outfile = open(token->str[1],
			O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (outfile < 0)
		return (flush_err(token, 1));
	dup2(outfile, STDOUT_FILENO);
	close(outfile);
	return (0);
}

int	redir_in_pipe(t_token *token)
{
	int	infile;

	if (access(token->str[1], R_OK) == -1)
		return (flush_err(token, 1));
	infile = open(token->str[1], O_RDONLY);
	if (infile < 0)
		return (flush_err(token, 1));
	dup2(infile, STDIN_FILENO);
	close(infile);
	return (0);
}

int	apply_single_redirect(t_token *token, int in_fork)
{
	int	exit_code;

	exit_code = 0;
	if (token->type == REDIR_OUT)
		exit_code = redir_out_pipe(token);
	else if (token->type == REDIR_OUT_TRUNC)
		exit_code = redir_out_trunc_pipe(token);
	else if (token->type == REDIR_IN)
		exit_code = redir_in_pipe(token);
	if (exit_code != 0 && in_fork == 1)
		exit(exit_code);
	return (exit_code);
}

void	cmd_exec_help(t_list *list, t_token *token, t_stock_fd *stock)
{
	stock->stdin_backup = dup(STDIN_FILENO);
	process_all_heredocs(list, token);
	dup2(stock->stdin_backup, STDIN_FILENO);
	close(stock->stdin_backup);
}
