/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 11:50:03 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/03 11:50:04 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	set_option_echo(char **str, t_token *token)
{
	if ((ft_strcmp(token->str[0], "echo")) && ft_arraylen(str) == 1)
		return (1);
	if (str[2] == NULL)
	{
		if (ft_strcmp(str[1], "-n"))
			return (2);
		else
			return (3);
	}
	if (ft_strcmp(str[1], "-n"))
		return (4);
	else
		return (0);
}

int	echo_double_help(char *tested, char *check, t_list *list)
{
	int	i;
	int	j;

	i = 0;
	while (tested[i] != '\0')
	{
		j = 0;
		while (tested[i + j] == check[j] && tested[i + j] != '\0'
			&& check[j] != '\0')
			j++;
		if (j == 2)
		{
			write(1, ft_itoa(list->last_exit), \
ft_strlen(ft_itoa(list->last_exit)));
			i += j;
		}
		else
		{
			write(1, &tested[i], 1);
			i++;
		}
	}
	return (0);
}

void	echo_help(t_token *token, int option, t_list *list)
{
	int	i;

	i = 1;
	if (option == 4)
		i++;
	while (token->str[i])
	{
		if (ft_strlen(token->str[i]) > 1)
			echo_double_help(token->str[i], "$?", list);
		else
			write(1, token->str[i], ft_strlen(token->str[i]));
		i++;
		if (token->str[i] != NULL)
			write(1, " ", 1);
	}
	if (option == 0)
		write(1, "\n", 1);
}

int	echo_cmd(t_token *token, t_list *list)
{
	int	option;

	option = (set_option_echo(token->str, token));
	if (option == 1)
		write(1, "\n", 1);
	else if (option == 2)
		write(1, "", 0);
	else if (option == 3)
	{
		write(1, token->str[1], ft_strlen(token->str[1]));
		write(1, "\n", 1);
	}
	else
		echo_help(token, option, list);
	return (0);
}
