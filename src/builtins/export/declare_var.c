/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   declare_var.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 19:54:08 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/05 19:54:09 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_declare_var(t_list **env, char *arg)
{
	t_list	*new_var;

	new_var = ft_lstnew(arg);
	if (!new_var)
		return (ft_export_err(arg, MALLOC_ERR));
	ft_lstadd_back(env, new_var);
	return (EXIT_SUCCESS);
}
