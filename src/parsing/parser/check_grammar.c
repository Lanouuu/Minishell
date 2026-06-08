/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_grammar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 15:50:23 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 15:50:25 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_check_double_quote_grammar(char *content)
{
	int	i;

	i = 0;
	while (content[i] != '\0')
		++i;
	if (content[i - 1] == '"' && ft_strlen(content) > 1)
		return (SUCCESS);
	return (FAILURE);
}

int	ft_check_single_quote_grammar(char *content)
{
	int	i;

	i = 0;
	while (content[i] != '\0')
		++i;
	if (content[i - 1] == '\'' && ft_strlen(content) > 1)
		return (SUCCESS);
	return (FAILURE);
}

int	ft_check_pipe_grammar(char *content)
{
	if (ft_strlen(content) == 1)
		return (SUCCESS);
	return (FAILURE);
}

int	ft_check_redirection_grammar(char *content)
{
	if (ft_strlen(content) > 2)
		return (FAILURE);
	return (SUCCESS);
}
