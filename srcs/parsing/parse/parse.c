/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 18:07:54 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/29 16:28:12 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static void	print_command_args(char **cmd, int cmd_num)
{
	int	j;

	printf("Commande %d: [", cmd_num);
	j = 0;
	while (cmd[j])
	{
		printf("\"%s\"", cmd[j]);
		if (cmd[j + 1])
			printf(", ");
		j++;
	}
	printf("]\n");
}

void	print_triple_list(char ***commands)
{
	int	i;

	if (!commands)
	{
		printf("Liste vide ou NULL\n");
		return ;
	}
	printf("=== Liste des commandes ===\n");
	i = 0;
	while (commands[i])
	{
		print_command_args(commands[i], i + 1);
		i++;
	}
	printf("=== Fin de la liste ===\n");
}

void	free_triple_list(char ***commands)
{
	int	i;
	int	j;

	if (!commands)
		return ;
	i = 0;
	while (commands[i])
	{
		j = 0;
		while (commands[i][j])
		{
			free(commands[i][j]);
			j++;
		}
		free(commands[i]);
		i++;
	}
	free(commands);
}

static int	*allocate_pipe_array(int size, char ***triple_commands)
{
	int	*pipe_array_temp;

	pipe_array_temp = malloc(sizeof(int) * (size + 1));
	if (!pipe_array_temp)
	{
		printf("*pipe_array don't malloc\n");
		free_triple_list(triple_commands);
		exit(93);
	}
	return (pipe_array_temp);
}

int	*set_pipe_array(char ***triple_commands)
{
	int	i;
	int	*pipe_array_temp;

	i = 0;
	while (triple_commands[i])
		i++;
	pipe_array_temp = allocate_pipe_array(i, triple_commands);
	i = 0;
	while (triple_commands[i])
	{
		pipe_array_temp[i] = ft_arraylen(triple_commands[i]);
		i++;
	}
	pipe_array_temp[i] = -1;
	return (pipe_array_temp);
}
