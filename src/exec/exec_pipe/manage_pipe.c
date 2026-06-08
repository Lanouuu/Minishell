/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 14:48:24 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/22 14:48:26 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_parent_routine(int pipefd[2], int *read_fd, int pid,
		int index_cmd)
{
	(void)pid;
	if (*read_fd != -1)
		close(*read_fd);
	if (index_cmd != 1)
		*read_fd = dup(pipefd[0]);
	if (*read_fd == -1)
		return (ft_close_pipe_fd(pipefd), EXIT_FAILURE);
	ft_close_pipe_fd(pipefd);
	return (EXIT_SUCCESS);
}

static void	ft_child_routine(t_shell *shell, t_cmd_list *cmd_list,
		int pipefd[2], int read_fd)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	close(pipefd[0]);
	if (shell->nb_cmd != shell->index_cmd)
		pipefd[0] = read_fd;
	ft_manage_child(shell, cmd_list, pipefd);
}

static int	ft_make_pipe(int index_cmd, int pipefd[2])
{
	if (index_cmd > 1)
	{
		if (pipe(pipefd) == -1)
			return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

static int	ft_manage_fork(t_shell *shell, t_cmd_list *cmd_list, int pipefd[2],
		int *read_fd)
{
	if (shell->pid == -1)
		return (EXIT_FAILURE);
	if (shell->pid > 0)
		ft_parent_routine(pipefd, read_fd, shell->pid, shell->index_cmd);
	if (shell->pid == 0)
		ft_child_routine(shell, cmd_list, pipefd, *read_fd);
	return (EXIT_SUCCESS);
}

int	ft_manage_pipe(t_shell *shell)
{
	int			pipefd[2];
	int			read_fd;
	t_cmd_list	*cmd_list;
	int			exit_status;
	int			prev_pid;

	cmd_list = shell->cmd;
	read_fd = -1;
	pipefd[0] = -1;
	pipefd[1] = -1;
	prev_pid = -1;
	while (shell->index_cmd > 0)
	{
		if (ft_make_pipe(shell->index_cmd, pipefd) == EXIT_FAILURE)
			return (ft_exit_prog(pipefd, read_fd, shell->pid, ERR_PIPE));
		shell->pid = fork();
		if (ft_manage_fork(shell, cmd_list, pipefd, &read_fd) == EXIT_FAILURE)
			return (ft_exit_prog(pipefd, read_fd, prev_pid, FORK_ERR));
		cmd_list = cmd_list->next;
		shell->index_cmd--;
		prev_pid = shell->pid;
	}
	exit_status = ft_get_exit_status(shell->pid);
	return (exit_status);
}
