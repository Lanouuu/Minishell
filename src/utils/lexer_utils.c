/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 15:55:56 by jaung             #+#    #+#             */
/*   Updated: 2024/04/25 15:55:57 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_get_nb_of_spaces(char *content)
{
	int	nb_space;
	int	i;

	nb_space = 0;
	i = 0;
	while (content[i] != '\0')
	{
		if (content[i] == ' ')
			++nb_space;
		++i;
	}
	return (nb_space);
}
