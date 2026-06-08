/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   second_tokenization_utils.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 16:14:08 by jaung             #+#    #+#             */
/*   Updated: 2024/05/03 16:14:09 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_link_lists(t_list **new, t_list **current, t_list *temp)
{
	if (*new != NULL)
	{
		(*new)->next = (*current)->next;
		(*current)->next = temp;
	}
}
