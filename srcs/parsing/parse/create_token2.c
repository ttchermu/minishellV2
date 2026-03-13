/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_token2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 18:36:58 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/25 18:37:16 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

void	create_token(char ***commands, t_list *list)
{
	int		i;

	if (!commands || !list)
		return ;
	i = 0;
	while (commands[i])
	{
		create_token_while(commands, list, i);
		i++;
	}
}
