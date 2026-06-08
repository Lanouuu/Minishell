/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <ade-fran@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 21:20:27 by marvin            #+#    #+#             */
/*   Updated: 2024/04/08 21:20:29 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(void)
{
	char	path[PATH_MAX];

	if (!getcwd(path, PATH_MAX))
	{
		if (ft_putstr_fd("pwd: error retrieving current directory: ",
				2) == EXIT_FAILURE)
			return (perror("pwd: write"), EXIT_FAILURE);
		perror("getcwd: cannot access parent directories");
		return (EXIT_FAILURE);
	}
	if (ft_putstr_fd(path, 1) == EXIT_FAILURE)
		return (perror("pwd: write"), EXIT_FAILURE);
	if (ft_putstr_fd("\n", 1) == EXIT_FAILURE)
		return (perror("pwd: write"), EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
