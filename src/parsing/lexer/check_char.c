/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 15:14:08 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 15:14:09 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_is_double_quote(char *line, int *i)
{
	if (line[*i] == '"')
	{
		(*i)++;
		while (line[*i] != '\0' && line[*i] != '"')
			(*i)++;
		if (line[*i] != '\0')
			(*i)++;
		return (1);
	}
	return (0);
}

int	ft_is_single_quote(char *line, int *i)
{
	if (line[*i] == '\'')
	{
		(*i)++;
		while (line[*i] != '\0' && line[*i] != '\'')
			(*i)++;
		if (line[*i] != '\0')
			(*i)++;
		return (1);
	}
	return (0);
}

int	ft_is_word(char *line, int *i)
{
	if (ft_isalnum(line[*i]))
	{
		while (line[*i] != '\0' && ft_isalnum(line[*i]))
			(*i)++;
		return (1);
	}
	return (0);
}

int	ft_is_pipe(char *line, int *i)
{
	if (line[*i] == '|')
	{
		(*i)++;
		return (1);
	}
	return (0);
}
