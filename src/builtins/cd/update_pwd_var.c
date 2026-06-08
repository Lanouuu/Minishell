/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_pwd_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/12 16:30:11 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/12 16:30:15 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_update_dir_var(t_list **env, char *old_pwd, char *pwd)
{
	char	*var_oldpwd;
	char	*var_pwd;

	var_oldpwd = NULL;
	var_pwd = NULL;
	var_oldpwd = ft_strjoin("OLDPWD=", old_pwd);
	if (!var_oldpwd)
		return (EXIT_FAILURE);
	var_pwd = ft_strjoin("PWD=", pwd);
	if (!var_pwd)
		return (ft_clean_pwd(var_oldpwd, var_pwd), EXIT_FAILURE);
	if (ft_manage_export(env, var_oldpwd) == EXIT_FAILURE)
		return (ft_clean_pwd(var_oldpwd, var_pwd), EXIT_FAILURE);
	if (ft_manage_export(env, var_pwd) == EXIT_FAILURE)
		return (ft_clean_pwd(var_oldpwd, var_pwd), EXIT_FAILURE);
	return (ft_clean_pwd(var_oldpwd, var_pwd), EXIT_SUCCESS);
}
