/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_one_exe.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 10:49:57 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/18 10:49:59 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_exe_parent_routine(void)
{
	int	child_status;
	int	exit_status;

	exit_status = 0;
	wait(&child_status);
	if (WIFEXITED(child_status))
		exit_status = WEXITSTATUS(child_status);
	else if (WIFSIGNALED(child_status))
	{
		if (WTERMSIG(child_status) == 3)
		{
			exit_status = 131;
			if (ft_putstr_fd("quit (core dumped)\n", 2) == EXIT_FAILURE)
				return (perror("write"), 1);
		}
		else if (WTERMSIG(child_status) == 2)
		{
			exit_status = 130;
			if (ft_putstr_fd("\n", 1) == EXIT_FAILURE)
				return (perror("write"), 1);
		}
	}
	else
		exit_status = EXIT_SUCCESS;
	return (exit_status);
}

static void	ft_exe_child_routine(t_shell *shell)
{
	t_child	data;
	int		err;

	err = 1;
	ft_init_child_data(&data);
	if (ft_manage_exe_files(shell->cmd, &data.infile, &data.outfile,
			data.heredoc) == EXIT_FAILURE)
		ft_exit_child(&data, shell, err);
	ft_close_exe_fd(data.outfile, data.infile);
	if (shell->cmd->cmd_table)
	{
		data.env_tab = ft_make_env_tab(shell->env);
		if (!data.env_tab)
			ft_exit_child(&data, shell, err);
		data.paths = ft_split_path_var(data.env_tab);
		if (errno == ENOMEM)
			ft_exit_child(&data, shell, err);
		data.cmd_path = ft_search_path(data.paths, shell->cmd->cmd_table[0],
				&err);
		if (!data.cmd_path)
			ft_exit_child(&data, shell, err);
		if (execve(data.cmd_path, shell->cmd->cmd_table, data.env_tab) == -1)
			ft_exit_child(&data, shell, err);
	}
	ft_free_child(&data, shell);
}

int	ft_exec_one_exe(t_shell *shell)
{
	int	pid;
	int	exit_status;

	exit_status = 0;
	pid = fork();
	if (pid == -1)
		return (ft_exec_errors(FORK_ERR), 1);
	if (pid == 0)
		ft_exe_child_routine(shell);
	return (ft_exe_parent_routine());
}
