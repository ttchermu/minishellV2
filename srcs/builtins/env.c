/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 20:05:32 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/11 20:05:32 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	env_cmd(t_list *list)
{
	int		i;
	int		j;
	bool	printenv;

	i = 0;
	while (list->envp[i])
	{
		j = 0;
		printenv = true;
		while (list->envp[i][j] && list->envp[i][j] != '=')
			j++;
		if (list->envp[i][j] == '=')
		{
			if (list->envp[i][j + 1] == '\0')
				printenv = false;
		}
		else
			printenv = false;
		if (printenv == true)
			printf("%s\n", list->envp[i]);
		i++;
	}
	return (0);
}
