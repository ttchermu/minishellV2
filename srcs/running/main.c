/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 16:43:26 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 21:39:11 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	g_heredoc_interrupted = 0;

void	sigint_handler(int signo)
{
	(void)signo;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

int	main(int ac, char **av, char **envp)
{
	t_list	list;

	print_decoration();
	if (ac != 1)
	{
		printf("Only one argument with ./ is allowed\n");
		return (1);
	}
	if (av[0][0] != '.' || av[0][1] != '/')
		return (1);
	init_list(&list, envp);
	setup_signals();
	while (main_loop(&list))
	{
		free_all(&list);
		list.first = NULL;
		list.nb_elem = 0;
	}
	free_complete_list(&list);
	cleanup_readline();
	return (0);
}
