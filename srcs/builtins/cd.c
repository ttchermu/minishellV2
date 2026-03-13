/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 13:10:13 by ttchermu          #+#    #+#             */
/*   Updated: 2025/06/24 01:19:34 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	cd_cmd(t_token *token, t_list *list)
{
	char	*home;

	if (ft_arraylen(token->str) == 1)
	{
		home = find_env_var("HOME", list->envp, 0);
		if (!home)
		{
			write(STDERR_FILENO, "bash: cd: HOME not set\n", 23);
			return (1);
		}
		if (chdir(home) == -1)
		{
			free(home);
			return (flush_err(token, 1));
		}
		free(home);
	}
	else
	{
		if (chdir(token->str[1]) == -1)
			return (flush_err(token, 1));
	}
	return (0);
}
