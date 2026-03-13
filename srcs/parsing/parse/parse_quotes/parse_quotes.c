/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 13:15:28 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/07 11:40:41 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../include/minishell.h"

bool	valid_quote(char *str)
{
	bool	cur_single_quote;
	bool	cur_double_quote;
	int		i;

	i = 0;
	cur_single_quote = false;
	cur_double_quote = false;
	while (str[i])
	{
		if (str[i] == '\'' && !cur_double_quote)
			cur_single_quote = !cur_single_quote;
		else if (str[i] == '\"' && !cur_single_quote)
			cur_double_quote = !cur_double_quote;
		i++;
	}
	return (!cur_single_quote && !cur_double_quote);
}

char	**parse_quote(char *str)
{
	char	**result;

	if (!str || !*str)
		return (NULL);
	if (!valid_quote(str))
	{
		print_error("Invalid quotes in string");
		return (NULL);
	}
	result = parse_quote_2(str);
	return (result);
}
