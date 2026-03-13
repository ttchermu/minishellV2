/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ttchermu <ttchermu@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 18:37:48 by evdalmas          #+#    #+#             */
/*   Updated: 2025/07/03 12:01:30 by ttchermu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

static void	init_expansion_state(t_quote_state *state, char **result)
{
	state->is_single_quote = false;
	state->is_double_quote = false;
	*result = ft_strdup("");
}

static char	*handle_quote_char(char c, char *result, t_quote_state *state)
{
	if (c == '\'' && !state->is_double_quote)
		state->is_single_quote = !state->is_single_quote;
	else if (c == '"' && !state->is_single_quote)
		state->is_double_quote = !state->is_double_quote;
	return (handle_regular_char(c, result));
}

static char	*process_current_char(char *str, int *i, t_expand_context *ctx,
		char *result)
{
	char	*var_value;

	if (str[*i] == '\\' && str[*i + 1] == '$')
		handle_backslash_dollar(&result, i);
	else if ((str[*i] == '\'' && !ctx->state->is_double_quote)
		|| (str[*i] == '"' && !ctx->state->is_single_quote))
	{
		result = handle_quote_char(str[*i], result, ctx->state);
		(*i)++;
	}
	else if (str[*i] == '$' && !ctx->state->is_single_quote)
	{
		var_value = handle_dollar_expansion(str, i, ctx->envp, ctx->last_exit);
		result = ft_strjoin_free(result, var_value);
		free(var_value);
	}
	else
		result = handle_regular_char(str[(*i)++], result);
	return (result);
}

char	*expand_str_hdoc(char *str, char **envp, int last_exit)
{
	char				*result;
	int					i;
	t_quote_state		state;
	t_expand_context	ctx;

	init_expansion_state(&state, &result);
	ctx.envp = envp;
	ctx.last_exit = last_exit;
	ctx.state = &state;
	i = 0;
	while (str[i])
		result = process_current_char(str, &i, &ctx, result);
	return (result);
}

char	*expand_string(char *str, char **envp, int last_exit)
{
	char	*result;
	char	*var_value;
	int		i;

	result = ft_strdup("");
	i = 0;
	while (str[i])
	{
		if (str[i] == '\\' && str[i + 1] == '$')
			handle_backslash_dollar(&result, &i);
		else if (str[i] == '$')
		{
			var_value = handle_dollar_expansion(str, &i, envp, last_exit);
			result = ft_strjoin_free(result, var_value);
			free(var_value);
		}
		else
			result = handle_regular_char(str[i++], result);
	}
	return (result);
}
