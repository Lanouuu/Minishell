/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   childs_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 18:14:03 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/22 18:14:05 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_close_child_fd(t_child *data, int pipefd[2])
{
	ft_close_exe_fd(data->outfile, data->infile);
	ft_close_pipe_fd(data->heredoc);
	ft_close_pipe_fd(pipefd);
}

static void	ft_first_child(t_shell *shell, t_cmd_list *cmd_list, int pipefd[2])
{
	t_child	data;

	shell->err = EXIT_FAILURE;
	ft_init_multi_child_data(&data);
	if (ft_manage_first_child_files(cmd_list, &data, pipefd) == EXIT_FAILURE)
		ft_exit_multi_child(&data, shell, cmd_list, pipefd);
	ft_close_child_fd(&data, pipefd);
	if (cmd_list->cmd_table)
	{
		if (ft_if_builtins(cmd_list->cmd_table))
		{
			if (ft_do_builtins(shell, cmd_list->cmd_table) == EXIT_FAILURE)
				ft_exit_multi_child(&data, shell, cmd_list, pipefd);
		}
		else
		{
			if (ft_do_execve(shell, &data, cmd_list, &shell->err)
				== EXIT_FAILURE)
				ft_exit_multi_child(&data, shell, cmd_list, pipefd);
		}
	}
	ft_free_child(&data, shell);
	exit(0);
}

static void	ft_last_child(t_shell *shell, t_cmd_list *cmd_list, int pipefd[2])
{
	t_child	data;

	shell->err = EXIT_FAILURE;
	ft_init_multi_child_data(&data);
	if (ft_manage_last_child_files(cmd_list, &data, pipefd) == EXIT_FAILURE)
		ft_exit_multi_child(&data, shell, cmd_list, pipefd);
	ft_close_child_fd(&data, pipefd);
	if (cmd_list->cmd_table)
	{
		if (ft_if_builtins(cmd_list->cmd_table))
		{
			if (ft_do_builtins(shell, cmd_list->cmd_table) == EXIT_FAILURE)
				ft_exit_multi_child(&data, shell, cmd_list, pipefd);
		}
		else
		{
			if (ft_do_execve(shell, &data, cmd_list, &shell->err)
				== EXIT_FAILURE)
				ft_exit_multi_child(&data, shell, cmd_list, pipefd);
		}
	}
	ft_free_child(&data, shell);
	exit(0);
}

static void	ft_inter_child(t_shell *shell, t_cmd_list *cmd_list, int pipefd[2])
{
	t_child	data;

	shell->err = EXIT_FAILURE;
	ft_init_multi_child_data(&data);
	if (ft_manage_inter_child_files(cmd_list, &data, pipefd) == EXIT_FAILURE)
		ft_exit_multi_child(&data, shell, cmd_list, pipefd);
	ft_close_child_fd(&data, pipefd);
	if (cmd_list->cmd_table)
	{
		if (ft_if_builtins(cmd_list->cmd_table))
		{
			if (ft_do_builtins(shell, cmd_list->cmd_table) == EXIT_FAILURE)
				ft_exit_multi_child(&data, shell, cmd_list, pipefd);
		}
		else
		{
			if (ft_do_execve(shell, &data, cmd_list, &shell->err)
				== EXIT_FAILURE)
				ft_exit_multi_child(&data, shell, cmd_list, pipefd);
		}
	}
	ft_free_child(&data, shell);
	exit(0);
}

void	ft_manage_child(t_shell *shell, t_cmd_list *cmd_list, int pipefd[2])
{
	if (shell->index_cmd == shell->nb_cmd)
		ft_first_child(shell, cmd_list, pipefd);
	else if (shell->index_cmd == 1)
		ft_last_child(shell, cmd_list, pipefd);
	else
		ft_inter_child(shell, cmd_list, pipefd);
}
