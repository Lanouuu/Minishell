/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_table_utils2.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 14:13:26 by jaung             #+#    #+#             */
/*   Updated: 2024/05/03 14:13:26 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_concatenate_not_spaced_word(t_list **args, t_cmd_list **new, int *i)
{
	while (ft_is_a_word(*args) && !ft_spaced_word(*args))
	{
		(*new)->cmd_table[*i] = ft_str_rejoin((*new)->cmd_table[*i],
				(*args)->content);
		if ((*new)->cmd_table[*i] == NULL)
			return (FAILURE);
		*args = (*args)->next;
		if (ft_is_a_word(*args) && ft_spaced_word(*args))
		{
			(*new)->cmd_table[*i] = ft_str_rejoin((*new)->cmd_table[*i],
					(*args)->content);
			if ((*new)->cmd_table[*i] == NULL)
				return (FAILURE);
			*args = (*args)->next;
			break ;
		}
	}
	(*i)++;
	return (SUCCESS);
}
