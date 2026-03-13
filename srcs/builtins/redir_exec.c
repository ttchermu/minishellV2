/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 19:07:30 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/08 18:10:21 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	setup_child_pipe(t_list *list, t_stock_fd *stock, t_token *token)
{
	if (stock->i != 0)
	{
		dup2(stock->last, STDIN_FILENO);
		if (stock->last >= 0)
			close(stock->last);
	}
	close(stock->fd[0]);
	dup2(stock->fd[1], STDOUT_FILENO);
	close(stock->fd[1]);
	if (token->next != NULL && token->next->type != CMD)
		ft_redirect(list, token->next, 1);
}

int	cmd_left(t_token *token)
{
	t_token	*temp;
	int		cmd_count;

	cmd_count = 0;
	temp = token;
	while (temp)
	{
		if (temp->type == CMD)
			cmd_count++;
		temp = temp->next;
	}
	if (cmd_count == 0)
		return (0);
	return (cmd_count);
}

t_token	*skip_redirections(t_token *token)
{
	while (token && token->type != CMD)
		token = token->next;
	return (token);
}

t_token	*find_next_cmd(t_token *token)
{
	if (!token)
		return (NULL);
	token = token->next;
	while (token && token->type != CMD)
		token = token->next;
	return (token);
}

int	child_pipe(t_stock_fd *stock, t_token *token, t_list *list, t_pids *pids)
{
	pid_t	pid;
	t_token	*cmd_token;

	cmd_token = skip_redirections(token);
	if (!cmd_token)
		return (stock->last);
	pid = fork();
	if (pid == 0)
	{
		restore_signals();
		setup_child_pipe(list, stock, token);
		if (is_builtins(cmd_token) == 1)
			exec_builtins(list, cmd_token, 1);
		else
			execve_help(cmd_token, list);
	}
	else if (pid > 0)
	{
		add_pid(pids, pid);
		child_fd_help(stock);
	}
	return (stock->last);
}
