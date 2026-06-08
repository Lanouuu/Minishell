/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_exe_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 19:39:59 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/22 19:40:02 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_close_exe_fd(int outfile, int infile)
{
	if (outfile != -1)
		close(outfile);
	if (infile != -1)
		close(infile);
}
