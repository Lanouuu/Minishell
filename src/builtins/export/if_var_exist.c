/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   if_var_exist.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 19:26:50 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/05 19:26:53 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_if_var_exist(t_list *env, char *arg)
{
	int	size;

	size = 0;
	while (env)
	{
		size = ft_get_var_len(env->content);
		if (ft_strncmp(env->content, arg, size) == 0)
			return (1);
		env = env->next;
	}
	return (0);
}
