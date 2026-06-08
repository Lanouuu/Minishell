/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_prog.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/07 15:22:01 by ade-fran          #+#    #+#             */
/*   Updated: 2024/05/07 15:22:02 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_exit_prog(int pipefd[2], int prev_fd, int pid, int err)
{
	int	exit_status;

	exit_status = 1;
	if (err == FORK_ERR)
		ft_exec_errors(FORK_ERR);
	else if (err == ERR_PIPE)
		ft_exec_errors(ERR_PIPE);
	else if (err == DUP_ERR)
		ft_exec_errors(DUP_ERR);
	ft_close_pipe_fd(pipefd);
	if (prev_fd != -1)
		close(prev_fd);
	if (err == ERR_PIPE && pid == -1)
		return (exit_status);
	else if (err == FORK_ERR && pid == -1)
		return (254);
	else
		exit_status = ft_get_exit_status(pid);
	return (exit_status);
}
