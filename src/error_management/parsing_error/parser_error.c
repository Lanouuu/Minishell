/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 15:33:49 by jaung             #+#    #+#             */
/*   Updated: 2024/04/15 15:33:50 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_parser_error(int err)
{
	if (err == PIPE_ERR)
	{
		if (write(2, "syntax error near unexpected token `|'\n", 39) == -1)
			perror("write");
	}
	else if (err == DOUBLE_QUOTE_ERR)
	{
		if (write(2, "syntax error near unexpected token `\"'\n", 39) == -1)
			perror("write");
	}
	else if (err == SINGLE_QUOTE_ERR)
	{
		if (write(2, "syntax error near unexpected token `''\n", 39) == -1)
			perror("write");
	}
	else if (err == R_IN_ERR)
	{
		if (write(2, "syntax error near unexpected token `<'\n", 39) == -1)
			perror("write");
	}
	else if (err == R_OUT_ERR)
	{
		if (write(2, "syntax error near unexpected token `>'\n", 39) == -1)
			perror("write");
	}
}
