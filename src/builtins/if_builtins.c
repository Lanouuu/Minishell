/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   if_builtins.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 17:26:45 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/16 17:26:46 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_if_builtins(char **argv)
{
	if (argv != NULL)
	{
		if (ft_strcmp("cd", argv[0]) == 0)
			return (1);
		if (ft_strcmp("echo", argv[0]) == 0)
			return (1);
		if (ft_strcmp("env", argv[0]) == 0)
			return (1);
		if (ft_strcmp("export", argv[0]) == 0)
			return (1);
		if (ft_strcmp("pwd", argv[0]) == 0)
			return (1);
		if (ft_strcmp("unset", argv[0]) == 0)
			return (1);
		if (ft_strcmp("exit", argv[0]) == 0)
			return (1);
	}
	return (0);
}
