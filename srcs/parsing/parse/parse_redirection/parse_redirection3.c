/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirection3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 13:22:46 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/25 20:31:02 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

char	**create_redir_command(char *redir_op, char *filename)
{
	char	**result;

	result = malloc(sizeof(char *) * 3);
	result[0] = ft_strdup(redir_op);
	if (filename && ft_strlen(filename) > 0)
		result[1] = ft_strdup(filename);
	else
		result[1] = NULL;
	result[2] = NULL;
	return (result);
}

int	is_redirection(char *str)
{
	if (!str)
		return (0);
	if (ft_strcmp(str, ">") == 1)
		return (1);
	if (ft_strcmp(str, "<") == 1)
		return (1);
	if (ft_strcmp(str, ">>") == 1)
		return (1);
	if (ft_strcmp(str, "<<") == 1)
		return (1);
	return (0);
}

int	count_total_cmds(char ***str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (has_redirection_anywhere(str[i]))
			count += count_redirections_in_cmd(str[i]) + 1;
		else
			count++;
		i++;
	}
	return (count);
}

int	count_redirections_in_cmd(char **cmd)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (cmd[i])
	{
		if (is_redirection(cmd[i]))
		{
			count++;
			i += 2;
			continue ;
		}
		if (find_redirection_in_token(cmd[i]) >= 0)
			count++;
		i++;
	}
	return (count);
}

int	has_redirection_anywhere(char **cmd)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (is_redirection(cmd[i]))
			return (1);
		if (find_redirection_in_token(cmd[i]) >= 0)
			return (1);
		i++;
	}
	return (0);
}
