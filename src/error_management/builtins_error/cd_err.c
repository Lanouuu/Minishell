/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_err.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/12 15:53:40 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/12 15:53:44 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_cd_err(char **argv, char *old_pwd, char *pwd, int err)
{
	if (err == DIR_NOT_EXIST)
	{
		if (ft_putstr_fd("minishell: cd: ", 2) == EXIT_FAILURE)
			return (ft_clean_pwd(old_pwd, pwd), EXIT_FAILURE);
		perror(argv[1]);
		return (ft_clean_pwd(old_pwd, pwd), EXIT_FAILURE);
	}
	if (err == DIR_DELETED)
	{
		if (ft_putstr_fd("cd: error retrieving current directory: ",
				2) == EXIT_FAILURE)
			return (ft_clean_pwd(old_pwd, pwd), EXIT_FAILURE);
		perror("getcwd: cannot access parent directories");
	}
	if (err == TOO_MANY_ARG)
	{
		if (argv[2])
		{
			if (ft_putstr_fd("minishell: cd: too many arguments\n",
					2) == EXIT_FAILURE)
				return (EXIT_FAILURE);
			return (EXIT_FAILURE);
		}
	}
	return (EXIT_SUCCESS);
}
