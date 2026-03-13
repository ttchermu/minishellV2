/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:15:27 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/03 12:00:14 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	rebuild_envp(t_list *list, char **new_envp, int i)
{
	int		j;
	int		z;

	j = 0;
	z = 0;
	while (list->envp[j] != NULL)
	{
		if (j != i)
		{
			new_envp[z] = ft_strdup(list->envp[j]);
			free(list->envp[j]);
			j++;
			z++;
		}
		else
		{
			free(list->envp[j]);
			j++;
		}
	}
	new_envp[z] = NULL;
	free(list->envp);
	list->envp = new_envp;
}

void	delete_in_env(t_list *list, int i)
{
	int		j;
	char	**new_envp;

	j = 0;
	while (list->envp[j] != NULL)
		j++;
	new_envp = malloc(sizeof(char *) * j);
	if (!new_envp)
		print_error("delete in unset failed!\n");
	rebuild_envp(list, new_envp, i);
}

int	unset_cmd(t_list *list, t_token *token)
{
	int	i;
	int	var_len;

	i = 0;
	if (!token->str || token->str[1] == NULL)
		return (0);
	var_len = ft_strlen(token->str[1]);
	while (list->envp[i] != NULL)
	{
		if (ft_strncmp(list->envp[i], token->str[1], var_len) == 0
			&& list->envp[i][var_len] == '=')
		{
			delete_in_env(list, i);
			return (0);
		}
		i++;
	}
	return (0);
}
