/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_here_doc2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evdalmas <evdalmas@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:20:39 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/08 21:24:51 by evdalmas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static char	*init_result_buffer(char *str)
{
	char	*result;

	result = malloc(ft_strlen(str) + 1);
	return (result);
}

static void	handle_quotes(char *str, int *i, bool *is_simp_qte, bool *is_db_qte)
{
	if (str[*i] == '\'' && !(*is_db_qte))
		*is_simp_qte = !(*is_simp_qte);
	else if (str[*i] == '"' && !(*is_simp_qte))
		*is_db_qte = !(*is_db_qte);
}

char	*remove_quotes_heredoc(char *str)
{
	char	*result;
	int		i;
	int		j;
	bool	is_simple_quote;
	bool	is_double_quote;

	is_simple_quote = false;
	is_double_quote = false;
	result = init_result_buffer(str);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		handle_quotes(str, &i, &is_simple_quote, &is_double_quote);
		if (!(str[i] == '\'' && !is_double_quote) && \
!(str[i] == '"' && !is_simple_quote))
			result[j++] = str[i];
		i++;
	}
	result[j] = '\0';
	free(str);
	return (result);
}

int	here_doc_pipe(t_list *list, t_token *token)
{
	char	*temp_file;
	int		infile;
	int		ret;

	temp_file = create_temp_filename();
	if (!temp_file)
		return (1);
	ret = write_heredoc_content(list, token, temp_file);
	if (ret != 0)
	{
		free(temp_file);
		return (ret);
	}
	infile = open(temp_file, O_RDONLY);
	unlink(temp_file);
	free(temp_file);
	if (infile < 0)
		return (1);
	dup2(infile, STDIN_FILENO);
	close(infile);
	return (0);
}

void	process_help(int *last_fd, t_list *list, t_token *token, int *ctrl_d)
{
	if (*last_fd >= 0)
		close(*last_fd);
	*last_fd = create_heredoc_fd(list, token);
	if (*last_fd == -1)
		*ctrl_d = 1;
	token->is_processed = true;
}
