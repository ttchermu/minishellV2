/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils3.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 17:54:41 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/07 11:53:32 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

char	*handle_dollar_expansion(char *str, int *i, char **envp, int last_exit)
{
	char	*var_value;

	var_value = process_variable(str, i, envp, last_exit);
	return (var_value);
}

char	*handle_regular_char(char c, char *result)
{
	char	temp[2];

	temp[0] = c;
	temp[1] = '\0';
	result = ft_strjoin_free(result, temp);
	return (result);
}
