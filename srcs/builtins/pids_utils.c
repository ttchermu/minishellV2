/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pids_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 11:46:17 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/07 11:47:15 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

t_pids	*init_pids(int capacity)
{
	t_pids	*pids;

	pids = malloc(sizeof(t_pids));
	if (!pids)
		return (NULL);
	pids->pids = malloc(sizeof(pid_t) * capacity);
	if (!pids->pids)
	{
		free(pids);
		return (NULL);
	}
	pids->count = 0;
	pids->capacity = capacity;
	return (pids);
}

void	add_pid(t_pids *pids, pid_t pid)
{
	if (pids->count < pids->capacity)
		pids->pids[pids->count++] = pid;
}

void	wait_all_processes(t_pids *pids, t_list *list)
{
	int	status;
	int	i;

	ignore_signals();
	i = 0;
	while (i < pids->count)
	{
		waitpid(pids->pids[i], &status, 0);
		if (i == pids->count - 1)
		{
			if ((status & 0x7f) != 0 && (status & 0x7f) == SIGINT)
				write(1, "\n", 1);
			if ((status & 0x7f) != 0)
				list->last_exit = 128 + (status & 0x7f);
			else
				list->last_exit = (status >> 8) & 0xFF;
		}
		i++;
	}
	setup_signals();
}

void	free_pids(t_list *list)
{
	if (list)
	{
		if (list->pids)
		{
			if (list->pids->pids)
				free(list->pids->pids);
			free(list->pids);
			list->pids = NULL;
		}
	}
}
