/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debugparsing.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 18:24:22 by evdalmas          #+#    #+#             */
/*   Updated: 2025/06/30 19:17:41 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static size_t	calculate_total_length(char **array)
{
	int		i;
	size_t	total_len;

	if (!array)
		return (0);
	i = 0;
	total_len = 0;
	while (array[i])
	{
		total_len += ft_strlen(array[i]);
		total_len += 4;
		i++;
	}
	return (total_len + 1);
}

static char	*arraytostr(char **array)
{
	int		i;
	char	*str;
	size_t	total_len;

	if (!array)
		return (ft_strdup("[]"));
	total_len = calculate_total_length(array);
	str = malloc(sizeof(char) * total_len);
	if (!str)
		return (NULL);
	str[0] = '\0';
	i = 0;
	while (array[i])
	{
		ft_strcat(str, "[");
		ft_strcat(str, array[i]);
		if (array[i + 1])
			ft_strcat(str, "], ");
		else
			ft_strcat(str, "]");
		i++;
	}
	return (str);
}

static void	show_parsing3(t_token *tmp, char *type_str)
{
	char	*str;

	str = arraytostr(tmp->str);
	if (str)
	{
		printf("| %-20s | %-15s |\n", str, type_str);
		free(str);
	}
	else
		printf("| %-20s | %-15s |\n", "[]", type_str);
}

static void	show_parsing2(t_token *tmp)
{
	char	*type_str;

	while (tmp)
	{
		if (tmp->type == CMD)
			type_str = "CMD";
		else if (tmp->type == REDIR_IN)
			type_str = "REDIR_IN";
		else if (tmp->type == REDIR_OUT)
			type_str = "REDIR_OUT";
		else if (tmp->type == HERE_DOC)
			type_str = "HERE_DOC";
		else if (tmp->type == REDIR_OUT_TRUNC)
			type_str = "REDIR_OUT_TRUNC";
		else
			type_str = "UNKNOWN";
		show_parsing3(tmp, type_str);
		tmp = tmp->next;
	}
}

void	show_parsing(t_list *list)
{
	t_token	*tmp;

	if (!list)
		return ;
	tmp = list->first;
	printf("Parsing result (total tokens: %d):\n", list->nb_elem);
	printf("------------------------------------------\n");
	printf("| %-20s | %-15s |\n", "Token", "Type");
	printf("------------------------------------------\n");
	show_parsing2(tmp);
	printf("------------------------------------------\n");
}
