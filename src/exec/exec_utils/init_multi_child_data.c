/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_multi_child_data.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/14 19:49:22 by ade-fran          #+#    #+#             */
/*   Updated: 2024/05/14 19:49:24 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_init_multi_child_data(t_child *data)
{
	data->env_tab = NULL;
	data->cmd_path = NULL;
	data->paths = NULL;
	data->infile = -1;
	data->outfile = -1;
	data->heredoc[0] = -1;
	data->heredoc[1] = -1;
}
