/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_inter_child_file.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 15:02:11 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/25 15:02:13 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_do_dup(t_child *data, int pipefd[2])
{
	if (data->infile != -1)
	{
		if (dup2(data->infile, STDIN_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
	}
	else
	{
		if (dup2(pipefd[0], STDIN_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
	}
	if (data->outfile != -1)
	{
		if (dup2(data->outfile, STDOUT_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
	}
	else
	{
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

static void	ft_close_infile(int infile, int heredoc[2])
{
	if (infile != -1)
		close(infile);
	ft_close_pipe_fd(heredoc);
}

static void	ft_close_outfile(int outfile)
{
	if (outfile != -1)
		close(outfile);
}

static int	ft_open_files(t_cmd_list *cmd_list, t_child *data)
{
	int	i;

	i = 0;
	while (cmd_list->file[i])
	{
		if (cmd_list->file_type[i] == 0)
		{
			ft_close_infile(data->infile, data->heredoc);
			if (ft_first_child_infile(cmd_list->file[i], cmd_list->file_mode[i],
					&data->infile, data->heredoc) == EXIT_FAILURE)
				return (EXIT_FAILURE);
		}
		else if (cmd_list->file_type[i] == 1)
		{
			ft_close_outfile(data->outfile);
			if (ft_first_child_outfile(cmd_list->file[i],
					cmd_list->file_mode[i], &data->outfile) == EXIT_FAILURE)
				return (EXIT_FAILURE);
		}
		i++;
	}
	return (EXIT_SUCCESS);
}

int	ft_manage_inter_child_files(t_cmd_list *cmd_list, t_child *data,
		int pipefd[2])
{
	int	i;

	i = 0;
	if (cmd_list->file)
	{
		if (ft_open_files(cmd_list, data) == EXIT_FAILURE)
			return (EXIT_FAILURE);
	}
	if (ft_do_dup(data, pipefd) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
