/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_child_data.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 15:56:14 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/19 15:56:15 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_reset_sig(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

void	ft_init_child_data(t_child *data)
{
	ft_reset_sig();
	data->env_tab = NULL;
	data->cmd_path = NULL;
	data->paths = NULL;
	data->infile = -1;
	data->outfile = -1;
	data->heredoc[0] = -1;
	data->heredoc[1] = -1;
}
