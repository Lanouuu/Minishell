/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_child_outfile.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 14:35:49 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/25 14:35:51 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_last_child_outfile(char *outfile, int open_mode, int *fd)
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
