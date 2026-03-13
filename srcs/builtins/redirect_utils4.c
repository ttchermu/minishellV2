/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils4.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 11:52:34 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/08 23:39:36 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	min_two_cmd(int cmd_count, t_list *list, t_token *token)
{
	list->pids = init_pids(cmd_count);
	if (!list->pids)
		return ;
	while (token && cmd_left(token) > 1)
	{
		pipe(list->stock_fd->fd);
		list->stock_fd->last = \
child_pipe(list->stock_fd, token, list, list->pids);
		list->stock_fd->i++;
		token = token->next;
		if (token->type != CMD)
			token = token->next;
	}
	if (cmd_left(token) == 1)
		last_pipe(list->stock_fd->last, token, list);
	wait_all_processes(list->pids, list);
	free_pids(list);
}

void	dup2_and_close_backup(t_list *list)
{
	dup2(list->stock_fd->stdin_backup, STDIN_FILENO);
	close(list->stock_fd->stdin_backup);
}

void	cmd_exec(t_list *list)
{
	t_token		*token;
	int			cmd_count;

	token = list->first;
	init_stock_fd(list);
	cmd_count = cmd_left(token);
	if (cmd_count == 0)
	{
		if (check_heredocs(token))
			handle_heredocs_only(list, token);
		return ;
	}
	if (token->is_processed == false)
		handle_heredocs_only(list, token);
	if (cmd_count > 1)
	{
		list->stock_fd->stdin_backup = dup(STDIN_FILENO);
		if (process_all_heredocs_in_pipeline(list, token) == 0)
			min_two_cmd(cmd_count, list, token);
		dup2_and_close_backup(list);
	}
	else if (cmd_count == 1)
		last_pipe(list->stock_fd->last, token, list);
}

void	print_heredoc_warning(t_token *token)
{
	ft_putstr_fd("bash: warning: here-document at line", 2);
	ft_putstr_fd(" 1 delimited by end-of-file (wanted `", 2);
	ft_putstr_fd(token->str[1], 2);
	ft_putstr_fd("')\n", 2);
}

void	handle_heredocs_only(t_list *list, t_token *token)
{
	t_stock_fd	*stock;

	stock = list->stock_fd;
	stock->stdin_backup = dup(STDIN_FILENO);
	process_all_heredocs(list, token);
	dup2(stock->stdin_backup, STDIN_FILENO);
	close(stock->stdin_backup);
}
