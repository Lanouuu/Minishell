/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grammar2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 15:14:24 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 15:14:25 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_is_redirect_in(char *line, int *i)
{
	if (line[*i] == '<')
	{
		while (line[*i] == '<')
			(*i)++;
		return (1);
	}
	return (0);
}

int	ft_is_redirect_out(char *line, int *i)
{
	if (line[*i] == '>')
	{
		while (line[*i] == '>')
			(*i)++;
		return (1);
	}
	return (0);
}

int	ft_is_end_of_line(char *line, int *i)
{
	if (line[*i] == '\0')
		return (1);
	return (0);
}
