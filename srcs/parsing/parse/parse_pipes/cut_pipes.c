/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cut_pipes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 17:18:30 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/25 21:31:33 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

static int	count_total_commands(char **commands)
{
	int	count;
	int	i;

	count = 1;
	i = 0;
	while (commands[i])
	{
		if (ft_strcmp(commands[i], "|") == 1)
			count++;
		i++;
	}
	return (count);
}

static int	count_args_until_pipe(char **commands, int start)
{
	int	count;
	int	i;

	count = 0;
	i = start;
	while (commands[i] && ft_strcmp(commands[i], "|") == 0)
	{
		count++;
		i++;
	}
	return (count);
}

static char	**create_command(char **commands, int start, int arg_count)
{
	char	**cmd;
	int		i;

	cmd = malloc(sizeof(char *) * (arg_count + 1));
	if (!cmd)
		return (NULL);
	i = 0;
	while (i < arg_count)
	{
		cmd[i] = ft_strdup(commands[start + i]);
		if (!cmd[i])
		{
			while (--i >= 0)
				free(cmd[i]);
			free(cmd);
			return (NULL);
		}
		i++;
	}
	cmd[i] = NULL;
	return (cmd);
}

static void	process_commands(char ***result, char **commands)
{
	int	i;
	int	cmd_count;
	int	arg_count;

	i = 0;
	cmd_count = 0;
	while (commands[i])
	{
		arg_count = count_args_until_pipe(commands, i);
		if (arg_count > 0)
		{
			result[cmd_count] = create_command(commands, i, arg_count);
			cmd_count++;
			i += arg_count;
		}
		if (commands[i] && ft_strcmp(commands[i], "|") == 1)
			i++;
	}
	result[cmd_count] = NULL;
}

char	***cut_pipes(char **commands)
{
	char	***result;
	int		total_commands;

	if (!commands || !commands[0])
		return (NULL);
	total_commands = count_total_commands(commands);
	result = malloc(sizeof(char **) * (total_commands + 1));
	if (!result)
		return (NULL);
	process_commands(result, commands);
	return (result);
}
