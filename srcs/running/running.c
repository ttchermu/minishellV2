/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   running.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:43:59 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 23:59:30 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	exec(t_list *list, char *input)
{
	if (parse_input(input, list))
		cmd_exec(list);
	setup_signals();
}

int	jhon_piper(char *first_input)
{
	int		i;

	if (!first_input || ft_strlen(first_input) == 0)
		return (0);
	i = ft_strlen(first_input) - 1;
	while (i >= 0 && (first_input[i] == ' ' || first_input[i] == '\t'))
		i--;
	return (i >= 0 && first_input[i] == '|');
}

bool	does_exit(char **input)
{
	if (!check_basic_input(*input))
	{
		free(*input);
		*input = NULL;
		return (false);
	}
	if (jhon_piper(*input))
		print_error("bash : Unclosed '|'");
	return (!jhon_piper(*input));
}

static int	free_input(char **input)
{
	if (*input)
	{
		if (ft_strlen(*input) == 0)
		{
			free(*input);
			return (0);
		}
		free(*input);
	}
	return (1);
}

int	main_loop(t_list *list)
{
	char	*input;

	input = readline("minishell > ");
	if (!input)
	{
		printf("exit\n");
		return (0);
	}
	add_history(input);
	if (does_exit(&input))
	{
		exec(list, input);
		if (list->stock_fd)
		{
			free(list->stock_fd);
			list->stock_fd = NULL;
		}
	}
	return (free_input(&input));
}
