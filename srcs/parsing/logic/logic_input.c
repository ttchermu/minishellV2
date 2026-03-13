/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logic_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 21:55:58 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/07 11:39:50 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

void	print_good_error(char *input)
{
	if (ft_strlen(input) == 0 || input[0] == '!' || input[0] == ':'
		|| input[0] == ' ')
		return ;
	else if (input[0] == '<' || input[0] == '>' || input[0] == '|'
		|| input[0] == '&')
		print_error("bash: syntax error unexpected token");
	else if (input[0] == '/')
		printf("\033[1;31mbash: %s: Is a directory \033[0m\n", input);
	else
		printf("\033[1;31mbash: %s: command not found \033[0m\n", input);
}

bool	check_basic_input(char *input)
{
	int	logic;
	int	i;

	logic = 0;
	i = 0;
	while (input[i])
	{
		if (!ft_isprint(input[i]))
			return (false);
		if (ft_isalnum(input[i]))
			logic = 1;
		i++;
	}
	if (logic > 0)
		return (true);
	else
		print_good_error(input);
	return (false);
}
