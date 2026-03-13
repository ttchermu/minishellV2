/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 19:03:15 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/30 19:10:11 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	flush_err(t_token *token, int exit_code)
{
	write(STDERR_FILENO, "\033[1;31m", 7);
	write(STDERR_FILENO, "bash: ", 6);
	write(STDERR_FILENO, token->str[0], ft_strlen(token->str[0]));
	write(STDERR_FILENO, ": ", 2);
	if (exit_code == 127)
		write(STDERR_FILENO, "command not found\n", 18);
	else
	{
		if (token->str[1] != NULL)
		{
			write(STDERR_FILENO, token->str[1], ft_strlen(token->str[1]));
			write(STDERR_FILENO, ": ", 2);
		}
		perror("");
	}
	write(STDERR_FILENO, "\033[0m", 4);
	return (exit_code);
}

int	is_builtins(t_token *token)
{
	if (ft_strcmp(token->str[0], "echo"))
		return (1);
	else if (ft_strcmp(token->str[0], "cd"))
		return (1);
	else if (ft_strcmp(token->str[0], "pwd"))
		return (1);
	else if (ft_strcmp(token->str[0], "env"))
		return (1);
	else if (ft_strcmp(token->str[0], "exit"))
		return (1);
	else if (ft_strcmp(token->str[0], "export"))
		return (1);
	else if (ft_strcmp(token->str[0], "unset"))
		return (1);
	return (0);
}

int	exec_builtins(t_list *list, t_token *token, int in_fork)
{
	int	exit_code;

	exit_code = 0;
	if (ft_strcmp(token->str[0], "echo"))
		exit_code = echo_cmd(token, list);
	else if (ft_strcmp(token->str[0], "cd"))
		exit_code = cd_cmd(token, list);
	else if (ft_strcmp(token->str[0], "pwd"))
		exit_code = pwd_cmd();
	else if (ft_strcmp(token->str[0], "env"))
		exit_code = env_cmd(list);
	else if (ft_strcmp(token->str[0], "exit"))
		exit_code = exit_cmd(list, token);
	else if (ft_strcmp(token->str[0], "export"))
		exit_code = export_cmd(list, token);
	else if (ft_strcmp(token->str[0], "unset"))
		exit_code = unset_cmd(list, token);
	if (in_fork == 1)
		exit(exit_code);
	return (exit_code);
}
