/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 00:40:06 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 23:39:12 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

char	*find_env_var(char *searched, char **envp, int last_exit)
{
	int	i;
	int	temp;

	if (ft_strcmp(searched, "?") == 1)
	{
		temp = (unsigned char)last_exit;
		return (ft_itoa(temp));
	}
	if (ft_strcmp(searched, "UID") == 1)
	{
		temp = getuid();
		return (ft_itoa(temp));
	}
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], searched, ft_strlen(searched)) == 0)
		{
			if (envp[i][ft_strlen(searched)] == '=')
				return (ft_strdup(envp[i] + ft_strlen(searched) + 1));
		}
		i++;
	}
	return (ft_strdup(""));
}

bool	is_quoted_before(char *str, int max)
{
	int		nb_simple_quotes;
	int		nb_double_quotes;

	nb_simple_quotes = 0;
	nb_double_quotes = 0;
	while (max >= 0 && str[max] != '\0')
	{
		if (str[max] == '\'')
			nb_simple_quotes++;
		else if (str[max] == '"')
			nb_double_quotes++;
		max--;
	}
	return (nb_simple_quotes % 2 == 1 || nb_double_quotes % 2 == 1);
}

char	*get_var_name(char *str, int start, int *end)
{
	int		i;
	char	*var_name;
	bool	quoted;

	i = start;
	quoted = is_quoted_before(str, start - 1);
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_' || str[i] == '?' \
	|| str[i] == '"'))
	{
		if (quoted && str[i] == '"')
		{
			printf("STOPPED HERE %i, %i\n", start, i);
			break ;
		}
		i++;
	}
	*end = i;
	var_name = malloc(i - start + 1);
	if (!var_name)
		return (NULL);
	ft_strlcpy(var_name, str + start, i - start + 1);
	return (var_name);
}

char	*process_variable(char *str, int *i, char **envp, int last_exit)
{
	char	*var_name;
	char	*var_value;
	int		var_end;

	var_name = get_var_name(str, *i + 1, &var_end);
	if (var_name && ft_strlen(var_name) > 0)
	{
		var_value = find_env_var(var_name, envp, last_exit);
		*i = var_end;
		free(var_name);
		return (var_value);
	}
	else
	{
		*i = *i + 1;
		free(var_name);
		return (ft_strdup("$"));
	}
}

char	*handle_backslash_dollar(char **result, int *i)
{
	char	temp[2];

	temp[0] = '$';
	temp[1] = '\0';
	*result = ft_strjoin_free(*result, temp);
	*i = *i + 2;
	return (*result);
}
