/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtins.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/09 18:47:52 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/09 18:47:53 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_do_builtins(t_shell *shell, char **argv)
{
	if (ft_strcmp("cd", argv[0]) == 0)
		return (ft_cd(&shell->env, argv));
	if (ft_strcmp("echo", argv[0]) == 0)
		return (ft_echo(argv));
	if (ft_strcmp("env", argv[0]) == 0)
		return (ft_env(shell->env));
	if (ft_strcmp("export", argv[0]) == 0)
		return (ft_export(&shell->env, argv));
	if (ft_strcmp("pwd", argv[0]) == 0)
		return (ft_pwd());
	if (ft_strcmp("unset", argv[0]) == 0)
		return (ft_unset(&shell->env, argv));
	if (ft_strcmp("exit", argv[0]) == 0)
		return (ft_exit(shell, argv));
	return (EXIT_SUCCESS);
}
