/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_files.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/15 16:31:45 by ade-fran          #+#    #+#             */
/*   Updated: 2024/05/15 16:31:48 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_builtins_infiles(t_cmd_list *cmd, int i)
{
	int	infile;

	infile = -1;
	if (cmd->file_mode[i] == 0)
	{
		if (access(cmd->file[i], F_OK | R_OK) == -1)
			return (ft_file_errors(cmd->file[i]), EXIT_FAILURE);
		infile = open(cmd->file[i], O_RDONLY);
		if (infile == -1)
			return (ft_file_errors(cmd->file[i]), EXIT_FAILURE);
		close(infile);
	}
	return (EXIT_SUCCESS);
}

static int	ft_builtins_outfiles(char *outfile, int open_mode, int *fd)
{
	if (open_mode == 0)
	{
		(*fd) = open(outfile, O_CREAT | O_TRUNC | O_RDWR, 0744);
		if ((*fd) == -1)
			return (ft_file_errors(outfile), EXIT_FAILURE);
		if (access(outfile, F_OK | R_OK) == -1)
			return (ft_file_errors(outfile), EXIT_FAILURE);
	}
	else
	{
		(*fd) = open(outfile, O_CREAT | O_APPEND | O_RDWR, 0744);
		if ((*fd) == -1)
			return (ft_file_errors(outfile), EXIT_FAILURE);
		if (access(outfile, F_OK | R_OK) == -1)
			return (ft_file_errors(outfile), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	ft_builtins_files(t_cmd_list *cmd, int *fd)
{
	int	i;

	i = 0;
	if (cmd->file)
	{
		while (cmd->file[i])
		{
			if (*fd != -1)
				close(*fd);
			if (cmd->file_type[i] == 0)
			{
				if (ft_builtins_infiles(cmd, i) == EXIT_FAILURE)
					return (EXIT_FAILURE);
			}
			else if (cmd->file_type[i] == 1)
			{
				if (ft_builtins_outfiles(cmd->file[i], cmd->file_mode[i],
						fd) == EXIT_FAILURE)
					return (EXIT_FAILURE);
			}
			i++;
		}
	}
	return (EXIT_SUCCESS);
}
