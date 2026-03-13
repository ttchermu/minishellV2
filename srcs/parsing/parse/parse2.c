/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:35:37 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/07 20:11:00 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static void	check_pipe(char *input)
{
	int	i;

	i = ft_strlen(input);
	while (input[i] && (input[i] == ' ' || input[i] == '\t'))
		i--;
}

int	parse_input(char *input, t_list *list)
{
	char	**commands;
	char	***triple_commands;
	char	***old_triple_commands;

	commands = parse_quote(input);
	if (!commands)
		return (0);
	commands = parse_pipes(commands);
	if (!commands)
		return (0);
	triple_commands = cut_pipes(commands);
	old_triple_commands = triple_commands;
	triple_commands = parse_redirection(triple_commands, list);
	free_triple_list(old_triple_commands);
	create_token(triple_commands, list);
	free_triple_list(triple_commands);
	ft_free_array(commands);
	expander(list);
	merger(list);
	check_pipe(input);
	return (1);
}
