/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 12:25:59 by jaung             #+#    #+#             */
/*   Updated: 2024/04/17 12:26:00 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_init_shell(t_shell *shell, char **envp)
{
	shell->err = SUCCESS;
	shell->exit_status = 0;
	shell->env = ft_get_env(envp);
	if (errno == ENOMEM)
	{
		shell->exit_status = ENOMEM;
		errno = 0;
		exit(shell->exit_status);
	}
	shell->cmd = NULL;
	shell->pid = -1;
	shell->nb_heredoc = 0;
	shell->nb_hdoc_opended = 0;
	shell->nb_cmd = 0;
	return ;
}
