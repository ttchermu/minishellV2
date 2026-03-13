/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_here_doc3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:20:39 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 23:40:09 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	process_all_heredocs(t_list *list, t_token *start_token)
{
	t_token	*token;
	int		last_fd;
	int		ctrl_d;

	last_fd = -1;
	token = start_token;
	ctrl_d = 0;
	while (token && token->type != CMD)
	{
		if (token->type == HERE_DOC && !token->is_processed)
		{
			process_help(&last_fd, list, token, &ctrl_d);
			if (g_heredoc_interrupted)
				break ;
		}
		token = token->next;
	}
	if (last_fd >= 0)
	{
		dup2(last_fd, STDIN_FILENO);
		close(last_fd);
	}
	if (ctrl_d || g_heredoc_interrupted)
		return (1);
	return (0);
}

int	create_heredoc_fd(t_list *list, t_token *token)
{
	char	*temp_file;
	int		infile;
	int		ret;

	temp_file = create_temp_filename();
	if (!temp_file)
		return (-1);
	ret = write_heredoc_content(list, token, temp_file);
	if (ret != 0)
	{
		free(temp_file);
		return (-1);
	}
	infile = open(temp_file, O_RDONLY);
	unlink(temp_file);
	free(temp_file);
	return (infile);
}

int	write_heredoc_content(t_list *list, t_token *token, char *filename)
{
	int		fd;
	char	*input;
	int		result;

	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd < 0)
		return (1);
	g_heredoc_interrupted = 0;
	rl_event_hook = check_interrupt_hook;
	result = 1;
	while (result == 1)
	{
		result = write_heredoc_content_loop(&input, &fd, list, token);
		if (result == 2)
			return (1);
		if (result == 0)
			break ;
	}
	close(fd);
	rl_event_hook = NULL;
	return (0);
}
