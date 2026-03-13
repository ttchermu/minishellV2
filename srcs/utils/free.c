/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 00:09:00 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/07 11:15:20 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	free_all(t_list *list)
{
	t_token	*tmp;
	t_token	*next;

	if (!list || !list->first)
		return ;
	if (list->first)
	{
		tmp = list->first;
		while (tmp)
		{
			next = tmp->next;
			if (tmp->str)
				ft_free_array(tmp->str);
			free(tmp);
			tmp = next;
		}
		list->first = NULL;
		list->nb_elem = 0;
	}
	if (list->pids)
	{
		free_pids(list);
		list->pids = NULL;
	}
}

void	ft_free_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	free_complete_list(t_list *list)
{
	if (!list)
		return ;
	free_all(list);
	if (list->stock_fd)
	{
		free(list->stock_fd);
		list->stock_fd = NULL;
	}
	if (list->envp)
	{
		ft_free_array(list->envp);
		list->envp = NULL;
	}
}
