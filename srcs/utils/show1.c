/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   show1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evann <evann@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/30 14:47:48 by evdalmas          #+#    #+#             */
/*   Updated: 2025/04/28 08:28:18 by evann            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_error(char *message)
{
	printf("\033[1;31m%s\033[0m\n", message);
}

void	init_list(t_list *list, char **envp)
{
	list->first = NULL;
	list->last_exit = 0;
	list->envp = strdup_array(envp);
	if (!list->envp)
	{
		print_error("Failed to duplicate environment variables");
		exit(1);
	}
	list->stock_fd = NULL;
	list->pids = NULL;
	list->nb_elem = 0;
}

void	free_list(t_list *list)
{
	t_token	*current;
	t_token	*next;

	current = list->first;
	while (current)
	{
		next = current->next;
		free(current->str);
		free(current);
		current = next;
	}
	list->first = NULL;
	list->nb_elem = 0;
}
