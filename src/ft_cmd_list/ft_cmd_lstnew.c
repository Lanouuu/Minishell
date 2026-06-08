/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/17 12:02:45 by jaung             #+#    #+#             */
/*   Updated: 2023/11/23 12:40:07 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../inc/minishell.h"

t_cmd_list	*ft_cmd_lstnew(void)
{
	t_cmd_list	*a;

	a = malloc(sizeof(t_cmd_list));
	if (!a)
		return (NULL);
	a->cmd_table = NULL;
	a->next = NULL;
	a->file = NULL;
	a->file_mode = NULL;
	a->file_type = NULL;
	return (a);
}
