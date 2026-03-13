/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirection4.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 14:19:42 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/03 12:22:18 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

char	**copy_full_cmd(char **cmd)
{
	char	**result;
	int		i;
	int		len;

	len = 0;
	while (cmd[len])
		len++;
	result = malloc(sizeof(char *) * (len + 1));
	i = 0;
	while (i < len)
	{
		result[i] = ft_strdup(cmd[i]);
		i++;
	}
	result[i] = NULL;
	return (result);
}

int	process_separated_redirection(char **cmd, char ***commands, \
int cmd_index, int redir_pos)
{
	commands[cmd_index] = create_separated_redir(cmd, redir_pos);
	return (1);
}

int	process_token_redirection(char **cmd, char ***commands, \
int cmd_index, int token_pos)
{
	int		redir_pos;
	char	*redir_op;
	char	*filename;

	redir_pos = find_redirection_in_token(cmd[token_pos]);
	extract_redir_parts(cmd[token_pos], redir_pos, &redir_op, &filename);
	commands[cmd_index] = create_redir_command(redir_op, filename);
	free(redir_op);
	if (filename)
		free(filename);
	return (1);
}

int	is_pipe_or_redirection(char *str)
{
	if (!str)
		return (0);
	if (ft_strcmp(str, "|") == 1)
		return (1);
	if (is_redirection(str))
		return (1);
	return (0);
}
