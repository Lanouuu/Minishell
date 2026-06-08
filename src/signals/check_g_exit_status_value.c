/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_g_exit_status_value.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 12:00:40 by jaung             #+#    #+#             */
/*   Updated: 2024/05/03 12:00:42 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

extern int	g_exit_status;

void	ft_check_g_exit_status_value(t_shell *shell)
{
	if (g_exit_status == 130)
	{
		shell->exit_status = 130;
		g_exit_status = 0;
	}
}
