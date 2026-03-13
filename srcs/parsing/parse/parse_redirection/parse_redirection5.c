/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirection5.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 20:31:45 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/25 21:10:24 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

int	validate_all_redirections(char ***str, t_list *list)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!validate_single_command(str[i], list))
			return (0);
		i++;
	}
	return (1);
}

int	validate_single_command(char **cmd, t_list *list)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (is_redirection(cmd[i]))
		{
			if (!validate_separated_redirection(cmd, i, list))
				return (0);
			i += 2;
			continue ;
		}
		if (find_redirection_in_token(cmd[i]) >= 0)
		{
			if (!validate_token_redirection(cmd[i], list))
				return (0);
		}
		i++;
	}
	return (1);
}

int	validate_separated_redirection(char **cmd, int pos, t_list *list)
{
	if (!cmd[pos + 1])
	{
		print_array(cmd);
		print_syntax_error();
		list->last_exit = 2;
		return (0);
	}
	return (1);
}

int	validate_token_redirection(char *token, t_list *list)
{
	int		redir_len;
	size_t	token_len;

	redir_len = find_redirection_in_token(token);
	token_len = ft_strlen(token);
	if (token_len == (size_t)redir_len)
	{
		print_syntax_error();
		list->last_exit = 2;
		return (0);
	}
	return (1);
}

void	print_syntax_error(void)
{
	ft_putstr_fd("bash: syntax error unexpected token \n", 2);
}
