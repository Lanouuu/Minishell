/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/09 16:40:44 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/09 16:40:46 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_cd(t_list **env, char **argv)
{
	char	*old_pwd;
	char	*pwd;

	old_pwd = NULL;
	pwd = NULL;
	if (!argv[1])
		return (EXIT_SUCCESS);
	if (ft_cd_err(argv, old_pwd, pwd, TOO_MANY_ARG) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	old_pwd = getcwd(NULL, PATH_MAX);
	if (errno == ENOMEM)
		return (EXIT_FAILURE);
	if (chdir(argv[1]) == -1)
		return (ft_cd_err(argv, old_pwd, pwd, DIR_NOT_EXIST));
	pwd = getcwd(NULL, PATH_MAX);
	if (errno == ENOENT)
	{
		if (ft_cd_err(argv, old_pwd, pwd, DIR_DELETED) == EXIT_FAILURE)
			return (EXIT_FAILURE);
	}
	if (errno == ENOMEM)
		return (ft_clean_pwd(old_pwd, pwd), EXIT_FAILURE);
	if (ft_update_dir_var(env, old_pwd, pwd) == EXIT_FAILURE)
		return (ft_clean_pwd(old_pwd, pwd), EXIT_FAILURE);
	return (ft_clean_pwd(old_pwd, pwd), EXIT_SUCCESS);
}
