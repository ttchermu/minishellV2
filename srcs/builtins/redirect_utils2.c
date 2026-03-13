/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 01:27:22 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 23:40:13 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	check_heredocs(t_token *token)
{
	t_token	*temp;

	temp = token;
	while (temp && temp->type != CMD)
	{
		if (temp->type == HERE_DOC)
			return (1);
		temp = temp->next;
	}
	return (0);
}

void	init_stock_fd(t_list *list)
{
	t_stock_fd	*temp;

	if (list->stock_fd)
	{
		list->stock_fd->i = 0;
		list->stock_fd->last = -1;
		list->stock_fd->stdin_backup = -1;
		return ;
	}
	temp = malloc(sizeof(t_stock_fd));
	if (!temp)
	{
		ft_free_array(list->envp);
		free_all(list);
		printf("stock fd malloc failed\n");
		exit(1);
	}
	temp->i = 0;
	temp->last = -1;
	temp->stdin_backup = -1;
	list->stock_fd = temp;
}

int	count_cmds_from_token(t_token *token)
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
	return (cmd_count);
}

int	process_all_heredocs_loop(t_token *token, t_list *list, int *last_fd)
{
	if (token->type == HERE_DOC && !token->is_processed)
	{
		if (*last_fd >= 0)
			close(*last_fd);
		*last_fd = create_heredoc_fd(list, token);
		if (*last_fd < 0)
		{
			setup_signals();
			return (1);
		}
		token->is_processed = true;
	}
	return (0);
}

int	process_all_heredocs_in_pipeline(t_list *list, t_token *start_token)
{
	t_token	*token;
	int		last_fd;
	int		result;

	last_fd = -1;
	token = start_token;
	ignore_signals();
	special_signal_handler();
	result = 0;
	while (token && result == 0)
	{
		result = process_all_heredocs_loop(token, list, &last_fd);
		if (result == 1)
			return (1);
		token = token->next;
	}
	setup_signals();
	if (last_fd >= 0)
	{
		dup2(last_fd, STDIN_FILENO);
		close(last_fd);
	}
	return (0);
}
