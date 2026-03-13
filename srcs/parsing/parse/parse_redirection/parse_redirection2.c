/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirection2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 13:22:46 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/03 12:21:27 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

int	is_redirection_token(char **cmd, int pos)
{
	if (is_redirection(cmd[pos]))
		return (1);
	if (pos > 0 && is_redirection(cmd[pos - 1]))
		return (1);
	if (find_redirection_in_token(cmd[pos]) >= 0)
		return (1);
	return (0);
}

int	find_redirection_in_token(char *token)
{
	char	*redirections[4];
	int		i;
	int		pos;

	redirections[0] = ">>";
	redirections[1] = "<<";
	redirections[2] = ">";
	redirections[3] = "<";
	i = 0;
	while (i < 4)
	{
		pos = find_substr_at_start(token, redirections[i]);
		if (pos >= 0)
			return (pos);
		i++;
	}
	return (-1);
}

int	find_substr_at_start(char *str, char *substr)
{
	int	len;

	len = ft_strlen(substr);
	if (ft_strncmp(str, substr, len) == 0)
		return (len);
	return (-1);
}

void	extract_redir_parts(char *token, int redir_len, char **redir, \
char **file)
{
	size_t	token_len;

	*redir = ft_substrn(token, 0, (size_t)redir_len);
	token_len = ft_strlen(token);
	if (token_len > (size_t)redir_len)
		*file = ft_substrn(token, (unsigned int)redir_len, \
token_len - (size_t)redir_len);
	else
		*file = NULL;
}

char	**create_separated_redir(char **cmd, int redir_pos)
{
	char	**result;

	result = malloc(sizeof(char *) * 3);
	result[0] = ft_strdup(cmd[redir_pos]);
	if (cmd[redir_pos + 1])
		result[1] = ft_strdup(cmd[redir_pos + 1]);
	else
		result[1] = NULL;
	result[2] = NULL;
	return (result);
}
