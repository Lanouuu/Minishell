/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 11:10:09 by jaung             #+#    #+#             */
/*   Updated: 2023/11/24 11:50:57 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*temp;

	if (!lst || !del || !(*lst))
		return ;
	temp = *lst;
	while (temp)
	{
		*lst = (*lst)->next;
		if (temp->content != NULL)
			del(temp->content);
		free(temp);
		temp = *lst;
	}
}
