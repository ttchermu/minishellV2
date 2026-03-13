/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 14:00:27 by evdalmas          #+#    #+#             */
/*   Updated: 2025/05/10 15:00:00 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

char	**ft_malloc_error(char **tab)
{
	size_t	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (NULL);
}

int	is_quote(char c)
{
	return (c == '\'' || c == '"');
}

size_t	ft_count_words_in_quotes(char const *s, char c, size_t *i, \
char *current_quote)
{
	size_t	nb_words;

	nb_words = 0;
	while (s[*i])
	{
		if (is_quote(s[*i]))
		{
			if (*current_quote == 0)
				*current_quote = s[*i];
			else if (*current_quote == s[*i])
				*current_quote = 0;
		}
		if (s[*i] == c && *current_quote == 0)
		{
			nb_words++;
			while (s[*i] && s[*i] == c)
				(*i)++;
			continue ;
		}
		(*i)++;
	}
	return (nb_words);
}

size_t	ft_count_words(char const *s, char c, size_t *i)
{
	size_t	nb_words;
	char	current_quote;

	nb_words = 0;
	current_quote = 0;
	while (s[*i] && s[*i] == c)
		(*i)++;
	nb_words += ft_count_words_in_quotes(s, c, i, &current_quote);
	return (nb_words);
}

size_t	ft_nb_words(char const *s, char c)
{
	size_t	i;
	size_t	nb_words;

	if (!s[0])
		return (0);
	i = 0;
	nb_words = ft_count_words(s, c, &i);
	if (s[i - 1] != c)
		nb_words++;
	return (nb_words);
}
