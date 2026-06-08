/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_export.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 16:40:03 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/08 16:40:06 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_manage_export(t_list **env, char *arg)
{
	if (ft_if_var_exist(*env, arg))
		return (ft_update_var(env, arg));
	else
		return (ft_declare_var(env, arg));
	return (EXIT_SUCCESS);
}
