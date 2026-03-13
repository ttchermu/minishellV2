/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:17:18 by ttchermu          #+#    #+#             */
/*   Updated: 2025/06/28 19:41:41 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	flush_exit(t_token *token, int exit_code, int len)
{
	write(STDERR_FILENO, "\033[1;31m", 7);
	write(STDERR_FILENO, "bash: ", 6);
	write(STDERR_FILENO, token->str[0], ft_strlen(token->str[0]));
	write(STDERR_FILENO, ": ", 2);
	if (len == 2)
	{
		write(STDERR_FILENO, token->str[1], ft_strlen(token->str[1]));
		write(STDERR_FILENO, ": ", 2);
		write(STDERR_FILENO, "numeric argument required\n", \
ft_strlen("numeric argument required\n"));
	}
	else
		write(STDERR_FILENO, "too many arguments\n", \
ft_strlen("too many arguments\n"));
	write(STDERR_FILENO, "\033[0m", 4);
	return (exit_code);
}

long long	ft_atoll(const char *str)
{
	long long		num;
	long long		i;
	long long		sign;

	num = 0;
	sign = 1;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-')
	{
		sign = sign * -1;
		i++;
	}
	else if (str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		num = num * 10 + (str[i] - '0');
		i++;
	}
	return (sign * num);
}

void	exit_help(t_list *list, t_token *token, int i)
{
	long long	exit_code;

	exit_code = 0;
	while (token->str[1][i])
	{
		if (ft_isdigit(token->str[1][i]))
			i++;
		else
		{
			write(1, "exit\n", 5);
			exit_code = flush_exit(token, 2, 2);
			free_all(list);
			ft_free_array(list->envp);
			exit(exit_code);
		}
	}
}

void	exit_one_arg(t_list *list)
{
	free_all(list);
	ft_free_array(list->envp);
	if (list->stock_fd)
		free(list->stock_fd);
	write(1, "exit\n", 5);
	exit(0);
}

int	exit_cmd(t_list *list, t_token *token)
{
	int			i;
	long long	exit_code;

	i = 0;
	if (ft_arraylen(token->str) == 1)
		exit_one_arg(list);
	if (ft_arraylen(token->str) > 1)
	{
		if ((token->str[1][0] == '+') || (token->str[1][0] == '-'))
			i++;
		exit_help(list, token, i);
		write(1, "exit\n", 5);
		if (ft_arraylen(token->str) > 2)
			return (flush_exit(token, 1, ft_arraylen(token->str)));
		exit_code = ft_atoll(token->str[1]);
		free_all(list);
		ft_free_array(list->envp);
		if (list->stock_fd)
			free(list->stock_fd);
		exit((unsigned char)exit_code);
	}
	return (0);
}
