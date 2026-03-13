/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirection.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 13:22:46 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/29 17:12:33 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

char	***parse_redirection(char ***str, t_list *list)
{
	char	***commands;
	int		i;
	int		j;

	if (!validate_all_redirections(str, list))
		return (NULL);
	commands = malloc(sizeof(char **) * (count_total_cmds(str) + 1));
	i = 0;
	j = 0;
	while (str[i])
	{
		j = process_single_command(str[i], commands, j, list);
		if (j == -1)
			return (NULL);
		i++;
	}
	commands[j] = NULL;
	return (commands);
}

int	process_single_command(char **cmd, char ***commands, int j, t_list *list)
{
	char	**clean_cmd;
	int		redir_count;

	if (!validate_single_command(cmd, list))
		return (-1);
	if (!has_redirection_anywhere(cmd))
	{
		commands[j] = copy_full_cmd(cmd);
		return (j + 1);
	}
	clean_cmd = extract_clean_command(cmd);
	if (clean_cmd && clean_cmd[0])
	{
		commands[j] = clean_cmd;
		j++;
	}
	redir_count = extract_redirections(cmd, commands, j);
	return (j + redir_count);
}

char	**extract_clean_command(char **cmd)
{
	char	**result;
	int		count;
	int		i;
	int		j;

	count = count_non_redir_args(cmd);
	if (count == 0)
		return (NULL);
	result = malloc(sizeof(char *) * (count + 1));
	i = 0;
	j = 0;
	while (cmd[i])
	{
		if (!is_redirection_token(cmd, i))
		{
			result[j] = ft_strdup(cmd[i]);
			j++;
		}
		i++;
	}
	result[j] = NULL;
	return (result);
}

int	extract_redirections(char **cmd, char ***commands, int start_j)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (cmd[i])
	{
		if (is_redirection(cmd[i]))
		{
			j += process_separated_redirection(cmd, commands, start_j + j, i);
			i += 2;
			continue ;
		}
		if (find_redirection_in_token(cmd[i]) >= 0)
		{
			j += process_token_redirection(cmd, commands, start_j + j, i);
		}
		i++;
	}
	return (j);
}

int	count_non_redir_args(char **cmd)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (cmd[i])
	{
		if (!is_redirection_token(cmd, i))
			count++;
		i++;
	}
	return (count);
}
