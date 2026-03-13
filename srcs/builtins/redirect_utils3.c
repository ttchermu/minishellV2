/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils3.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:36:20 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 21:22:03 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	heredoc_sigint_handler(int signo)
{
	(void)signo;
	g_heredoc_interrupted = 1;
	write(1, "\n", 1);
	rl_done = 1;
}

void	special_signal_handler(void)
{
	signal(SIGINT, heredoc_sigint_handler);
	signal(SIGQUIT, SIG_IGN);
}

static int	process_heredocs_if_needed(t_list *list, \
t_token *token, int in_fork)
{
	int	exit_code;

	if (!check_heredocs(token))
		return (0);
	ignore_signals();
	special_signal_handler();
	exit_code = process_all_heredocs(list, token);
	setup_signals();
	if (exit_code != 0 && in_fork == 1)
		exit(exit_code);
	return (exit_code);
}

static int	apply_other_redirects(t_token *token, int in_fork)
{
	int		exit_code;
	t_token	*current;

	exit_code = 0;
	current = token;
	while (current && current->type != CMD)
	{
		if (current->type != HERE_DOC)
		{
			exit_code = apply_single_redirect(current, in_fork);
			if (exit_code != 0)
				return (exit_code);
		}
		current = current->next;
	}
	return (0);
}

int	ft_redirect(t_list *list, t_token *token, int in_fork)
{
	int	exit_code;

	if (!token)
		return (0);
	exit_code = process_heredocs_if_needed(list, token, in_fork);
	if (exit_code != 0)
		return (exit_code);
	return (apply_other_redirects(token, in_fork));
}
