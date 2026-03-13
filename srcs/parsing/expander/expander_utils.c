/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 17:29:41 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 23:37:05 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

char	*handle_quoted_string(char *var, char **envp, int last_exit)
{
	char	*unquoted;
	char	*expanded;
	int		len;
	int		i;

	len = ft_strlen(var);
	if (len >= 2 && var[0] == '"' && var[len - 1] == '"')
	{
		unquoted = malloc(len - 1);
		if (!unquoted)
			return (NULL);
		i = 0;
		while (i < len - 2)
		{
			unquoted[i] = var[i + 1];
			i++;
		}
		unquoted[len - 2] = '\0';
		expanded = expand_string(unquoted, envp, last_exit);
		free(unquoted);
		return (expanded);
	}
	return (expand_string(var, envp, last_exit));
}

char	*expand_variable(char *var, char **envp, int last_exit)
{
	if (!var || !envp)
		return (NULL);
	if (var[0] == '\'')
		return (ft_strdup(var));
	if (!ft_strchr(var, '$'))
		return (ft_strdup(var));
	return (handle_quoted_string(var, envp, last_exit));
}

char	*add_quoted(char *expanded_str)
{
	char	*quoted_str;

	if (expanded_str)
	{
		quoted_str = malloc(ft_strlen(expanded_str) + 3);
		if (quoted_str)
		{
			quoted_str[0] = '"';
			ft_strcpy(quoted_str + 1, expanded_str);
			ft_strcat(quoted_str, "\"");
			free(expanded_str);
			expanded_str = quoted_str;
		}
	}
	return (expanded_str);
}

int	need_quote(char *str)
{
	int	len;

	if (!str)
		return (0);
	len = ft_strlen(str);
	if (len < 2)
		return (0);
	if (str[0] == '\'' && str[len - 1] == '\'')
		return (0);
	return (str[0] == '"' && str[1] != '"');
}

void	expander(t_list *list)
{
	t_token	*current;
	char	*expanded_str;
	int		i;

	current = list->first;
	while (current)
	{
		if (current->type == CMD)
		{
			i = 0;
			while (current->str[i])
			{
				expanded_str = expand_variable(current->str[i], list->envp, \
list->last_exit);
				if (need_quote(current->str[i]))
					expanded_str = add_quoted(expanded_str);
				free(current->str[i]);
				current->str[i] = expanded_str;
				i++;
			}
		}
		current = current->next;
	}
}
