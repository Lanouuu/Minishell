/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_signal_handler.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/17 17:08:45 by jaung             #+#    #+#             */
/*   Updated: 2024/05/17 17:08:46 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_heredoc_sigint(int signal)
{
	(void)signal;
	g_exit_status = 130;
	ft_printf("\n");
	rl_replace_line("", 0);
	close(STDIN_FILENO);
}
