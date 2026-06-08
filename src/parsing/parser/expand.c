/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/30 15:28:18 by jaung             #+#    #+#             */
/*   Updated: 2024/03/30 15:28:19 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_copy_word(char *content, t_lexer *lexer)
{
	while (content[lexer->i] && ft_is_not_alnum(content[lexer->i]) == TRUE)
	{
		lexer->expanded_var = ft_concatenate_char(lexer->expanded_var,
				content[lexer->i]);
		if (errno == ENOMEM)
			return (free(lexer->expanded_var), FAILURE);
		lexer->i++;
	}
	return (SUCCESS);
}

static int	ft_manage_dollar_special_case(char *content, t_lexer *lexer,
		t_list *args)
{
	if ((ft_is_quote_token(args->next) && ft_spaced_word(args) == TRUE)
		|| (ft_is_quote_token(args) && ft_spaced_word(args) == FALSE))
	{
		lexer->expanded_var = ft_concatenate_char(lexer->expanded_var,
				content[lexer->i]);
		if (lexer->expanded_var == NULL)
			return (FAILURE);
	}
	else if (!ft_is_quote_token(args) && ft_is_quote_token(args->next)
		&& ft_spaced_word(args) == FALSE)
	{
		lexer->expanded_var = ft_str_rejoin(lexer->expanded_var, NULL);
	}
	else if (args->next->token == EOL_TOKEN || args->next->token == WORD_TOKEN)
	{
		lexer->expanded_var = ft_concatenate_char(lexer->expanded_var,
				content[lexer->i]);
		if (lexer->expanded_var == NULL)
			return (FAILURE);
	}
	++lexer->i;
	return (SUCCESS);
}

static int	ft_get_exit_code_value(t_lexer *lexer, char **exit_code)
{
	lexer->expanded_var = ft_str_rejoin(lexer->expanded_var, *exit_code);
	if (lexer->expanded_var == NULL)
		return (FAILURE);
	lexer->i += 2;
	return (SUCCESS);
}

static int	ft_manage_expand(char *content, t_lexer *lexer, t_shell *shell,
		t_list *args)
{
	if (content[lexer->i + 1] == '?')
	{
		if (ft_get_exit_code_value(lexer, &shell->exit_code) == FAILURE)
			return (FAILURE);
	}
	else if (content[lexer->i + 1] == '\0' || content[lexer->i + 1] == '"')
	{
		if (ft_manage_dollar_special_case(content, lexer, args) == FAILURE)
			return (FAILURE);
	}
	else if (ft_is_not_alnum(content[lexer->i + 1]) == TRUE)
	{
		if (ft_copy_word(content, lexer) == FAILURE)
			return (FAILURE);
	}
	else
	{
		args->to_expand = 1;
		lexer->expanded_var = ft_copy_var_value(content, lexer, shell->env);
		if (lexer->expanded_var == MALLOC_FAIL)
			return (FAILURE);
	}
	return (SUCCESS);
}

char	*ft_expand(char *content, t_lexer *lexer, t_shell *shell, t_list *args)
{
	shell->exit_code = ft_itoa(shell->exit_status);
	if (shell->exit_code == MALLOC_FAIL)
		return (MALLOC_FAIL);
	lexer->expanded_var = NULL;
	while (content[lexer->i] != '\0')
	{
		if (ft_find_dollar(content[lexer->i]) == TRUE)
		{
			if (ft_manage_expand(content, lexer, shell, args) == FAILURE)
				return (free(shell->exit_code), content);
		}
		else
		{
			if (content[lexer->i] != '"')
				lexer->expanded_var = ft_concatenate_char(lexer->expanded_var,
						content[lexer->i]);
			if (errno == ENOMEM)
				return (free(shell->exit_code), free(lexer->expanded_var),
					content);
			++lexer->i;
		}
	}
	return (free(content), free(shell->exit_code), lexer->expanded_var);
}
