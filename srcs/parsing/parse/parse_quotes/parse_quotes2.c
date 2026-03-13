/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quotes2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 15:12:42 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/28 18:30:25 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

//TODO Fix la taille du malloc
char	**allocate_result_array(void)
{
	char	**result;

	result = malloc(sizeof(char *) * 1000);
	if (!result)
		return (NULL);
	result[0] = NULL;
	return (result);
}

void	add_token_to_result(char **result, char *token)
{
	int	i;

	i = 0;
	while (result[i])
		i++;
	result[i] = token;
	result[i + 1] = NULL;
}

char	*extract_substring(const char *str, int start, int end)
{
	char	*substr;
	int		len;

	len = end - start;
	substr = malloc(len + 1);
	if (!substr)
		return (NULL);
	ft_strlcpy(substr, str + start, len + 1);
	return (substr);
}

void	skip_whitespace(const char *str, int *i)
{
	while (str[*i] && (str[*i] == ' ' || str[*i] == '\t'))
		(*i)++;
}
