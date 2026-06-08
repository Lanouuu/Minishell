/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_var.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 19:52:09 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/05 19:52:10 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_update_var(t_list **env, char *arg)
{
	int		size;
	t_list	*temp;

	temp = *env;
	while (temp)
	{
		size = ft_get_var_len(temp->content);
		if (ft_strncmp(temp->content, arg, size) == 0)
		{
			free(temp->content);
			temp->content = ft_strdup(arg);
			if (!temp->content)
				return (ft_export_err(arg, MALLOC_ERR));
			return (EXIT_SUCCESS);
		}
		temp = temp->next;
	}
	return (EXIT_FAILURE);
}
