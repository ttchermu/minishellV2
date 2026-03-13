/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quotes3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 15:15:23 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/07 11:41:05 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

static int	find_quote_end(const char *str, int start, char quote)
{
	int	i;

	i = start + 1;
	while (str[i] && str[i] != quote)
		i++;
	return (i);
}

static int	get_token_end(const char *str, int i)
{
	int	end;

	if (str[i] == '|')
		return (i + 1);
	end = i;
	while (str[end] && str[end] != ' ' && str[end] != '\t' && str[end] != '|')
	{
		if (str[end] == '\'' || str[end] == '\"')
		{
			end = find_quote_end(str, end, str[end]);
			if (str[end] == '\'' || str[end] == '\"')
				end++;
		}
		else
		{
			while (str[end] && str[end] != ' ' && str[end] != '\t'
				&& str[end] != '\'' && str[end] != '\"' && str[end] != '|')
				end++;
		}
	}
	return (end);
}

static char	*extract_token(const char *str, int start, int end)
{
	char	*token;
	int		len;

	len = end - start;
	if (len <= 0)
		return (ft_strdup(""));
	token = malloc(len + 1);
	if (!token)
		return (NULL);
	ft_strlcpy(token, str + start, len + 1);
	return (token);
}

char	**parse_quote_2(const char *str)
{
	char	**result;
	int		i;
	int		start;
	int		end;
	int		token_count;

	result = allocate_result_array();
	if (!result)
		return (NULL);
	i = 0;
	token_count = 0;
	while (str[i])
	{
		skip_whitespace(str, &i);
		if (!str[i])
			break ;
		start = i;
		end = get_token_end(str, i);
		result[token_count] = extract_token(str, start, end);
		token_count++;
		i = end;
	}
	result[token_count] = NULL;
	return (result);
}
