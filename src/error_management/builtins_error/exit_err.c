/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_err.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/20 15:51:59 by ade-fran          #+#    #+#             */
/*   Updated: 2024/05/20 15:52:01 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_clear_for_exit(t_shell *shell)
{
	ft_free_shell(shell);
	rl_clear_history();
}

void	ft_exit_error(t_shell *shell, char *arg)
{
	if (ft_putstr_fd("minishell: exit: ", 2) == EXIT_FAILURE)
	{
		ft_clear_for_exit(shell);
		exit(EXIT_FAILURE);
	}
	if (ft_putstr_fd(arg, 2) == EXIT_FAILURE)
	{
		ft_clear_for_exit(shell);
		exit(EXIT_FAILURE);
	}
	if (ft_putstr_fd(": numeric argument required\n", 2) == EXIT_FAILURE)
	{
		ft_clear_for_exit(shell);
		exit(EXIT_FAILURE);
	}
	ft_clear_for_exit(shell);
	shell->exit_status = 2;
	exit(shell->exit_status);
}
