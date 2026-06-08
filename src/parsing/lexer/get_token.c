/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_grammar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 15:14:34 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 15:14:35 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_get_token(char *line, int *i)
{
	if (ft_is_double_quote(line, i))
		return (DOUBLE_QUOTE_TOKEN);
	else if (ft_is_single_quote(line, i))
		return (SINGLE_QUOTE_TOKEN);
	else if (ft_is_word(line, i))
		return (WORD_TOKEN);
	else if (ft_is_pipe(line, i))
		return (PIPE_TOKEN);
	else if (ft_is_redirect_in(line, i))
		return (R_IN_TOKEN);
	else if (ft_is_redirect_out(line, i))
		return (R_OUT_TOKEN);
	return (-1);
}
