/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 11:49:20 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/08 18:10:19 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	setup_last_pipe_fork(t_list *list, int last, t_token *token)
{
	if (last >= 0)
	{
		dup2(last, STDIN_FILENO);
		close(last);
	}
	if (token->next != NULL && token->next->type != CMD)
		ft_redirect(list, token->next, 1);
	if (token->next == NULL && token->type != CMD)
		ft_redirect(list, token, 1);
}

void	last_pipe_help(t_list *list, t_token *token, int last)
{
	int		status;
	pid_t	pid;

	pid = fork();
	if (pid == 0)
	{
		restore_signals();
		setup_last_pipe_fork(list, last, token);
		execve_help(token, list);
	}
	else if (pid > 0)
	{
		if (last >= 0)
			close(last);
		ignore_signals();
		waitpid(pid, &status, 0);
		setup_signals();
		if ((status & 0x7f) != 0 && (status & 0x7f) == SIGINT)
			write(1, "\n", 1);
		if ((status & 0x7f) != 0)
			list->last_exit = 128 + (status & 0x7f);
		else
			list->last_exit = (status >> 8) & 0xFF;
	}
}

void	last_pipe(int last, t_token *token, t_list *list)
{
	token = skip_redirections(token);
	if (!token)
	{
		if (last >= 0)
			close(last);
		return ;
	}
	if (is_builtins(token) == 1)
		list->last_exit = without_fork(last, token, list);
	else
		last_pipe_help(list, token, last);
}
