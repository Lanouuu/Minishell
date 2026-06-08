/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_one_cmd.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 14:44:14 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/17 14:44:16 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_manage_one_cmd(t_shell *shell)
{
	int	exit_status;

	exit_status = 0;
	if (ft_if_builtins(shell->cmd->cmd_table))
		exit_status = ft_exec_one_builtins(shell);
	else
		exit_status = ft_exec_one_exe(shell);
	return (exit_status);
}
