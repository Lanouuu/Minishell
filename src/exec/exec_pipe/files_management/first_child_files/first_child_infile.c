/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   first_child_infile.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/24 17:09:57 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/24 17:09:59 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_first_child_infile(char *infile, int open_mode, int *fd, int hdoc[2])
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
			return (ft_exec_errors(ERR_PIPE), EXIT_FAILURE);
		if (ft_putstr_fd(infile, hdoc[1]) == EXIT_FAILURE)
			return (EXIT_FAILURE);
		close(hdoc[1]);
		if (dup2(hdoc[0], STDIN_FILENO) == -1)
			return (ft_exec_errors(DUP_ERR), EXIT_FAILURE);
		*fd = -1;
	}
	return (EXIT_SUCCESS);
}
