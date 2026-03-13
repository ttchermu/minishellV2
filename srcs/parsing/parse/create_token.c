/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 00:12:50 by evdalmas          #+#    #+#             */
/*   Updated: 2025/05/11 00:12:50 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static int	copy_strings(char **dest, char **src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[i] = ft_strdup(src[i]);
		if (!dest[i])
		{
			while (--i >= 0)
				free(dest[i]);
			return (0);
		}
		i++;
	}
	dest[i] = NULL;
	return (1);
}

static char	**allocate_string_array(char **src)
{
	char	**str_array;
	int		len;

	len = ft_arraylen(src);
	str_array = malloc(sizeof(char *) * (len + 1));
	if (!str_array)
		return (NULL);
	return (str_array);
}

static void	init_token_fields(t_token *token, int type)
{
	token->type = type;
	token->next = NULL;
	token->prev = NULL;
	token->is_processed = (type != HERE_DOC);
}

static t_token	*create_single_token(char **src, int type)
{
	t_token	*new;
	char	**str_array;

	if (!src || !src[0])
		return (NULL);
	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	str_array = allocate_string_array(src);
	if (!str_array)
	{
		free(new);
		return (NULL);
	}
	if (!copy_strings(str_array, src))
	{
		free(str_array);
		free(new);
		return (NULL);
	}
	new->str = str_array;
	init_token_fields(new, type);
	return (new);
}

void	create_token_while(char ***commands, t_list *list, int i)
{
	t_token	*new;
	t_token	*tmp;

	new = create_single_token(commands[i], get_type(commands[i]));
	if (!new)
		return ;
	if (list->first == NULL)
	{
		list->first = new;
		list->nb_elem++;
	}
	else
	{
		tmp = list->first;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
		new->prev = tmp;
		list->nb_elem++;
	}
}
