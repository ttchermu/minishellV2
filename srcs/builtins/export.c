/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 13:10:54 by ttchermu          #+#    #+#             */
/*   Updated: 2025/07/08 23:55:13 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_export(t_list *list)
{
	int	i;
	int	j;

	i = 0;
	while (list->envp[i])
	{
		printf("declare -x ");
		j = 0;
		while (list->envp[i][j] && list->envp[i][j] != '=')
			j++;
		printf("%s", list->envp[i]);
		if (list->envp[i][j] == '=')
			if (list->envp[i][j + 1] == '\0')
				printf("\"\"");
		printf("\n");
		i++;
	}
}

char	*export_strdup(char *str)
{
	int		i;
	char	*temp;

	i = 0;
	while (str[i] && str[i] >= 33 && str[i] <= 126)
		i++;
	temp = malloc(sizeof(char) * (i + 1));
	if (!temp)
	{
		print_error("export_strdup : temp malloc failed\n");
		return (NULL);
	}
	i = 0;
	while (str[i] && str[i] >= 32 && str[i] <= 126)
	{
		temp[i] = str[i];
		i++;
	}
	temp[i] = '\0';
	return (temp);
}

int	is_valid_var_name(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	add_in_env(t_list *list, char *str)
{
	int		i;
	char	**temp;

	i = 0;
	while (list->envp[i])
		i++;
	temp = malloc(sizeof(char *) * (i + 2));
	if (!temp)
		return ;
	i = 0;
	while (list->envp[i])
	{
		temp[i] = ft_strdup(list->envp[i]);
		i++;
	}
	temp[i] = export_strdup(str);
	temp[i + 1] = NULL;
	ft_free_array(list->envp);
	list->envp = strdup_array(temp);
	ft_free_array(temp);
}

int	export_cmd(t_list *list, t_token *token)
{
	int		i;

	i = 0;
	if (ft_arraylen(token->str) == 1)
		print_export(list);
	else
	{
		if (!is_valid_var_name(token->str[1]))
		{
			print_error("export: not a valid identifier");
			return (1);
		}
		while (token->str[1][i] != '\0')
			i++;
		add_in_env(list, token->str[1]);
	}
	return (0);
}
