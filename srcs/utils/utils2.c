/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 00:14:43 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/20 17:35:20 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_array(char **array)
{
	int	i;

	i = 0;
	while (array[i])
	{
		printf("%s\n", array[i]);
		i++;
	}
}

int	get_type(char **src)
{
	if (!src || !src[0])
		return (CMD);
	if (ft_strncmp(src[0], ">>", 2) == 0)
		return (REDIR_OUT);
	else if (ft_strncmp(src[0], "<<", 2) == 0)
		return (HERE_DOC);
	else if (src[0][0] == '>')
		return (REDIR_OUT_TRUNC);
	else if (src[0][0] == '<')
		return (REDIR_IN);
	else
		return (CMD);
}
