/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 11:52:17 by jaung             #+#    #+#             */
/*   Updated: 2024/03/27 11:52:18 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_is_a_token_word(t_list *args)
{
	if (args->token == DOUBLE_QUOTE_TOKEN)
	{
		if (ft_check_double_quote_grammar(args->content) == FAILURE)
			return (DOUBLE_QUOTE_ERR);
	}
	else if (args->token == SINGLE_QUOTE_TOKEN)
	{
		if (ft_check_single_quote_grammar(args->content) == FAILURE)
			return (SINGLE_QUOTE_ERR);
	}
	return (SUCCESS);
}

static int	ft_is_not_a_token_word(t_list *args)
{
	if (args->token == PIPE_TOKEN)
	{
		if (ft_check_pipe_grammar(args->content) == FAILURE)
		{
			args->err = 1;
			return (PIPE_ERR);
		}
	}
	else if (args->token == R_IN_TOKEN || args->token == R_OUT_TOKEN)
	{
		if (ft_check_redirection_grammar(args->content) == FAILURE)
		{
			args->err = 1;
			if (args->token == R_IN_TOKEN)
				return (R_IN_ERR);
			else
				return (R_OUT_ERR);
		}
	}
	return (SUCCESS);
}

static int	ft_check_grammar_error(t_list *args)
{
	int	err;

	while (args != NULL)
	{
		err = ft_is_a_token_word(args);
		if (err != SUCCESS)
		{
			return (err);
		}
		err = ft_is_not_a_token_word(args);
		if (err != SUCCESS)
			return (err);
		args = args->next;
	}
	return (SUCCESS);
}

static int	ft_check_syntax_error(t_list *args, int *i)
{
	if (args->token == PIPE_TOKEN)
	{
		if (args->next->token == EOL_TOKEN || args->next->token == PIPE_TOKEN)
			return (PIPE_ERR);
		if (*i == 0)
			return (PIPE_ERR);
	}
	else if (args->token == R_IN_TOKEN)
	{
		if (args->next->token == EOL_TOKEN || args->next->token == R_OUT_TOKEN
			|| args->next->token == PIPE_TOKEN
			|| args->next->token == R_IN_TOKEN)
			return (R_IN_ERR);
	}
	else if (args->token == R_OUT_TOKEN)
	{
		if (args->next->token == EOL_TOKEN || args->next->token == R_OUT_TOKEN
			|| args->next->token == PIPE_TOKEN
			|| args->next->token == R_IN_TOKEN)
			return (R_OUT_ERR);
	}
	(*i)++;
	return (SUCCESS);
}

int	ft_parser(t_list *args)
{
	int	err;
	int	i;

	i = 0;
	err = ft_check_grammar_error(args);
	if (err != SUCCESS)
		return (err);
	while (args != NULL)
	{
		err = ft_check_syntax_error(args, &i);
		if (err != SUCCESS)
		{
			args->err = 1;
			return (err);
		}
		args = args->next;
	}
	return (err);
}
