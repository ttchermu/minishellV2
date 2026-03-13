/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 01:15:58 by evdalmas          #+#    #+#             */
/*   Updated: 2025/05/11 01:38:19 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

int	check_unclosed_quote(char current_quote)
{
	if (current_quote != 0)
	{
		print_error("Unclosed quote detected");
		return (1);
	}
	return (0);
}

void	ft_get_next_word(char **next_word, size_t *next_word_len, char c)
{
	size_t	i;
	char	current_quote;

	*next_word += *next_word_len;
	*next_word_len = 0;
	i = 0;
	current_quote = 0;
	while (**next_word && **next_word == c)
		(*next_word)++;
	while ((*next_word)[i])
	{
		if (is_quote((*next_word)[i]))
		{
			if (current_quote == 0)
				current_quote = (*next_word)[i];
			else if (current_quote == (*next_word)[i])
				current_quote = 0;
		}
		else if ((*next_word)[i] == c && current_quote == 0)
			break ;
		(*next_word_len)++;
		i++;
	}
	if (check_unclosed_quote(current_quote))
		*next_word_len = 0;
}

char	**handle_unclosed_quote(void)
{
	char	**tab;

	tab = (char **)malloc(sizeof(char *) * 2);
	if (!tab)
		return (NULL);
	tab[0] = (char *)malloc(sizeof(char));
	if (!tab[0])
		return (ft_malloc_error(tab));
	tab[0][0] = '\0';
	tab[1] = NULL;
	return (tab);
}

char	**allocate_tab(char const *s, char c)
{
	char	**tab;

	tab = (char **)malloc(sizeof(char *) * (ft_nb_words(s, c) + 1));
	if (!tab)
		return (NULL);
	return (tab);
}

int	fill_tab(char **tab, char const *s, char c)
{
	char	*next_word;
	size_t	next_word_len;
	size_t	i;

	i = 0;
	next_word = (char *)s;
	next_word_len = 0;
	while (i < ft_nb_words(s, c))
	{
		ft_get_next_word(&next_word, &next_word_len, c);
		if (next_word_len == 0)
			return (0);
		tab[i] = (char *)malloc(sizeof(char) * (next_word_len + 1));
		if (!tab[i])
			return (0);
		ft_strlcpy(tab[i], next_word, next_word_len + 1);
		i++;
	}
	tab[i] = NULL;
	return (1);
}
