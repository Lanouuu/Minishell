/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 14:31:24 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/16 14:31:26 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_manage_exec(t_shell *shell)
{
	int	exit_status;

	exit_status = 0;
	shell->nb_cmd = ft_cmd_lstsize(shell->cmd);
	shell->index_cmd = shell->nb_cmd;
	reset_signal();
	if (shell->nb_cmd == 1)
		exit_status = ft_manage_one_cmd(shell);
	else if (shell->nb_cmd > 1)
		exit_status = ft_manage_pipe(shell);
	return (exit_status);
}
