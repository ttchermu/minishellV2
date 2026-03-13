/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 11:25:07 by evdalmas          #+#    #+#             */
/*   Updated: 2025/02/23 20:02:36 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

char	*ft_substrn(char const *s, unsigned int start, size_t len)
{
	char	*result;
	size_t	i;

	if (!s)
		return (NULL);
	if (start > (size_t)ft_strlen(s))
		return (ft_strdup(""));
	if (len > (size_t)ft_strlen(s + start))
		len = (size_t)ft_strlen(s + start);
	result = malloc(sizeof(char) * (len + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (i < len && s[start + i] != '\0')
	{
		result[i] = s[start + i];
		i++;
	}
	result[i] = '\0';
	return (result);
}

int	ft_substr(char *tested, char *check)
{
	int	i;
	int	j;

	i = 0;
	while (tested[i] != '\0')
	{
		j = 0;
		if (tested[i] == check[j])
		{
			while (tested[i] == check[j] && tested[i] != '\0'
				&& check[j] != '\0')
			{
				i++;
				j++;
			}
			if (check[j] == '\0')
				return (1);
		}
		i++;
	}
	return (0);
}
