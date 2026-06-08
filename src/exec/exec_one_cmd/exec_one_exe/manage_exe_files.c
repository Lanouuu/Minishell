/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_exe_files.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 15:22:23 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/19 15:22:25 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_do_dup(t_cmd_list *cmd, int *infile, int *outfile,
		int index_infile)
{
	if (*infile != -1 && cmd->file_mode[index_infile] == 0)
	{
		if (dup2(*infile, STDIN_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
	}
	if (*outfile != -1)
	{
		if (dup2(*outfile, STDOUT_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

static void	ft_close_infile(int infile, int hdoc[2])
{
	if (infile != -1)
		close(infile);
	ft_close_pipe_fd(hdoc);
}

static void	ft_close_outfile(int outfile)
{
	if (outfile != -1)
		close(outfile);
}

static int	ft_open_files(t_cmd_list *cmd, int *infile, int *outfile,
		int hdoc[2])
{
	int	i;
	int	index_infile;

	i = 0;
	index_infile = 0;
	while (cmd->file[i])
	{
		if (cmd->file_type[i] == 0)
		{
			ft_close_infile(*infile, hdoc);
			if (ft_exe_infile(cmd->file[i], cmd->file_mode[i], infile,
					hdoc) == EXIT_FAILURE)
				return (-1);
			index_infile = i;
		}
		else if (cmd->file_type[i] == 1)
		{
			ft_close_outfile(*outfile);
			if (ft_exe_outfile(cmd->file[i], cmd->file_mode[i],
					outfile) == EXIT_FAILURE)
				return (-1);
		}
		i++;
	}
	return (index_infile);
}

int	ft_manage_exe_files(t_cmd_list *cmd, int *infile, int *outfile, int hdoc[2])
{
	int	index_infile;

	index_infile = 0;
	if (cmd->file)
	{
		index_infile = ft_open_files(cmd, infile, outfile, hdoc);
		if (index_infile == -1)
			return (EXIT_FAILURE);
	}
	if (ft_do_dup(cmd, infile, outfile, index_infile) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
