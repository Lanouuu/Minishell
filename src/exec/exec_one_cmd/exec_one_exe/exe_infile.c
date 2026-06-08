/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exe_infile.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 14:05:24 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/19 14:05:26 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_exe_infile(char *infile, int open_mode, int *fd, int hdoc[2])
{
	if (open_mode == 0)
	{
		if (access(infile, F_OK | R_OK) == -1)
			return (ft_file_errors(infile), EXIT_FAILURE);
		(*fd) = open(infile, O_RDONLY);
		if ((*fd) == -1)
			return (ft_file_errors(infile), EXIT_FAILURE);
	}
	else
	{
		if (pipe(hdoc) == -1)
			return (EXIT_FAILURE);
		if (ft_putstr_fd(infile, hdoc[1]) == EXIT_FAILURE)
			return (EXIT_FAILURE);
		close(hdoc[1]);
		if (dup2(hdoc[0], STDIN_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
		close(hdoc[0]);
		*fd = -1;
	}
	return (EXIT_SUCCESS);
}
