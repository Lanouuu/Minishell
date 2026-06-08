/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_exit_status.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/07 15:24:45 by ade-fran          #+#    #+#             */
/*   Updated: 2024/05/07 15:24:49 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_manage_exit_sig(int *exit_status, int *child_status)
{
	if (WTERMSIG(*child_status) == 3)
	{
		*exit_status = 131;
		if (ft_putstr_fd("quit (core dumped)\n", 2) == EXIT_FAILURE)
			return (perror("write"), EXIT_FAILURE);
	}
	else if (WTERMSIG(*child_status) == 2)
		*exit_status = 130;
	return (EXIT_SUCCESS);
}

static void	ft_last_child_status(int *child_status, int *exit_status)
{
	*exit_status = 0;
	if (WIFEXITED(*child_status))
		*exit_status = WEXITSTATUS(*child_status);
	else if (WIFSIGNALED(*child_status))
	{
		if (ft_manage_exit_sig(exit_status,
				child_status) == EXIT_FAILURE)
			*exit_status = EXIT_FAILURE;
	}
	else
		*exit_status = EXIT_SUCCESS;
}

int	ft_get_exit_status(int pid)
{
	int	child_status;
	int	wait_status;
	int	exit_status;
	int	flag;

	wait_status = 0;
	exit_status = 0;
	child_status = 0;
	flag = 0;
	while (wait_status != -1)
	{
		wait_status = wait(&child_status);
		if (WTERMSIG(child_status) == 2)
			flag = 1;
		if (wait_status == pid)
			ft_last_child_status(&child_status, &exit_status);
	}
	if (flag)
	{
		if (ft_putstr_fd("\n", 1) == EXIT_FAILURE)
			return (perror("write"), EXIT_FAILURE);
	}
	return (exit_status);
}
