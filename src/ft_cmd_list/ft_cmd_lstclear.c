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
#include "../../inc/minishell.h"

void	ft_cmd_lstclear(t_cmd_list **cmd_lst)
{
	t_cmd_list	*temp;

	if (!*cmd_lst)
		return ;
	temp = *cmd_lst;
	while (temp)
	{
		*cmd_lst = (*cmd_lst)->next;
		ft_free_strtab((temp)->cmd_table);
		ft_free_strtab((temp)->file);
		if (temp->file_mode != NULL)
			free((temp)->file_mode);
		if (temp->file_type != NULL)
			free((temp)->file_type);
		free(temp);
		temp = *cmd_lst;
	}
}
