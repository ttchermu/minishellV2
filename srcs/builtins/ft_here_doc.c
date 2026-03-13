/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_here_doc.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 01:26:56 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/08 23:39:53 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*create_temp_filename(void)
{
	static int	counter = 0;
	char		*num_str;
	char		*filename;

	num_str = ft_itoa(counter++);
	filename = ft_strjoin("/tmp/.heredoc_", num_str);
	free(num_str);
	return (filename);
}

static int	check_delimiter_match(char *input, char *delimiter)
{
	if (!input || !delimiter)
		return (0);
	return (ft_strcmp(input, delimiter) == 1);
}

void	putstfr_fd_and_free(t_list *list, char *in, int *fd)
{
	char	*ex_in;

	ex_in = expand_str_hdoc(in, list->envp, list->last_exit);
	ex_in = remove_quotes_heredoc(ex_in);
	ft_putstr_fd(ex_in, *fd);
	ft_putstr_fd("\n", *fd);
	free(ex_in);
	free(in);
}

int	check_interrupt_hook(void)
{
	if (g_heredoc_interrupted)
	{
		rl_done = 1;
		return (1);
	}
	return (0);
}

int	write_heredoc_content_loop(char **input, int *fd, \
	t_list *list, t_token *token)
{
	*input = NULL;
	*input = readline("> ");
	if (g_heredoc_interrupted)
	{
		if (*input)
			free(*input);
		close(*fd);
		rl_event_hook = NULL;
		return (2);
	}
	if (!*input)
	{
		print_heredoc_warning(token);
		return (0);
	}
	if (check_delimiter_match(*input, token->str[1]))
	{
		free(*input);
		return (0);
	}
	putstfr_fd_and_free(list, *input, fd);
	return (1);
}
