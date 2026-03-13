/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 10:52:20 by ttchermu          #+#    #+#             */
/*   Updated: 2025/05/16 11:03:22 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

int	ft_strcmp(char *tested, char *check)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (ft_strlen(tested) != ft_strlen(check))
		return (0);
	while (tested[i] != '\0' && check[j] != '\0')
	{
		if (tested[i] == check[j])
		{
			i++;
			j++;
		}
		else
			return (0);
	}
	if (tested[i] == '\0' && check[j] == '\0')
		return (1);
	else
		return (0);
}
