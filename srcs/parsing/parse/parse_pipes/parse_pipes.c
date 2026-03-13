/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_pipes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 17:47:51 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/21 16:07:17 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

static void	process_command(char **result, char **commands, int *i, int *j)
{
	if (ft_strcmp(commands[*i], "|") == 0)
		result[(*j)++] = ft_strdup(commands[*i]);
	else
		result[(*j)++] = ft_strdup(commands[*i]);
}

char	**parse_pipes(char **commands)
{
	char	**result;
	int		i;
	int		j;

	result = allocate_result_array();
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (commands[i])
	{
		process_command(result, commands, &i, &j);
		i++;
	}
	result[j] = NULL;
	ft_free_array(commands);
	return (result);
}
