/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 13:02:22 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 13:02:23 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_print_env(t_list *env)
{
	while (env)
	{
		if (ft_putstr_fd(env->content, 1) == EXIT_FAILURE)
			return (perror("print env: write"), EXIT_FAILURE);
		if (ft_putstr_fd("\n", 1) == EXIT_FAILURE)
			return (perror("print env: write"), EXIT_FAILURE);
		env = env->next;
	}
	return (EXIT_SUCCESS);
}
