/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 14:05:16 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/07 11:44:55 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	execve_help(t_token *token, t_list *list)
{
	char	*path;

	if (token->type == CMD)
	{
		path = find_command_path(token->str[0], list->envp);
		if (path && access(path, X_OK) == 0)
		{
			if (execve(path, token->str, list->envp) == -1)
			{
				free(path);
				exit(flush_err(token, 1));
			}
			free(path);
		}
		else
		{
			if (path)
				free(path);
			exit(flush_err(token, 127));
		}
	}
}

void	child_fd_help(t_stock_fd *stock)
{
	if (stock->i != 0)
		if (stock->last >= 0)
			close(stock->last);
	close(stock->fd[1]);
	stock->last = stock->fd[0];
}

int	apply_redirections_for_builtin(t_list *list, t_token *token)
{
	int	exit_code;

	exit_code = 0;
	if (token->next != NULL && token->next->type != CMD)
		exit_code = ft_redirect(list, token->next, 0);
	else if (token->type != CMD)
		exit_code = ft_redirect(list, token, 0);
	return (exit_code);
}

int	without_fork(int last, t_token *token, t_list *list)
{
	int		exit_code;
	int		stdin_backup;
	int		stdout_backup;

	while (token && token->type != CMD)
		token = token->next;
	if (!token)
		return (0);
	stdin_backup = dup(STDIN_FILENO);
	stdout_backup = dup(STDOUT_FILENO);
	exit_code = 0;
	if (last >= 0)
	{
		dup2(last, STDIN_FILENO);
		close(last);
	}
	exit_code = apply_redirections_for_builtin(list, token);
	if (exit_code == 0 && is_builtins(token) == 1)
		exit_code = exec_builtins(list, token, 0);
	dup2(stdin_backup, STDIN_FILENO);
	dup2(stdout_backup, STDOUT_FILENO);
	close(stdin_backup);
	close(stdout_backup);
	return (exit_code);
}
