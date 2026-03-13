/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 22:50:25 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 23:52:35 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static void	copy_char_to_result(char *result, char *str, int *i, int *j)
{
	result[*j] = str[*i];
	(*j)++;
	(*i)++;
}

static char	*process_quotes(char *str)
{
	char	*result;
	int		i;
	int		j;
	bool	in_single;
	bool	in_double;

	if (ft_strchr(str, '=') != 0)
		return (ft_strdup(str));
	result = allocate_result(str);
	if (!result)
		return (NULL);
	init_quote_state(&in_single, &in_double, &i, &j);
	while (str[i])
	{
		if (is_quote_char(str[i], in_single, in_double))
		{
			toggle_quote_state(str[i++], &in_single, &in_double);
		}
		else
			copy_char_to_result(result, str, &i, &j);
	}
	result[j] = '\0';
	return (result);
}

static void	process_token_strings(t_token *token)
{
	char	*clean_str;
	int		i;

	if (!token->str)
		return ;
	i = 0;
	while (token->str[i])
	{
		clean_str = process_quotes(token->str[i]);
		if (clean_str)
		{
			free(token->str[i]);
			token->str[i] = clean_str;
		}
		i++;
	}
}

void	merger(t_list *list)
{
	t_token	*current;

	if (!list || !list->first)
		return ;
	current = list->first;
	while (current)
	{
		process_token_strings(current);
		current = current->next;
	}
}
