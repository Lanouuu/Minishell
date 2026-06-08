/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_child.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/23 22:03:00 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/23 22:03:03 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_free_child(t_child *data, t_shell *shell)
{
	ft_free_strtab(data->env_tab);
	ft_free_strtab(data->paths);
	free(data->cmd_path);
	ft_close_exe_fd(data->outfile, data->infile);
	ft_close_pipe_fd(data->heredoc);
	ft_lstclear(&shell->env, &free);
	ft_cmd_lstclear(&shell->cmd);
	rl_clear_history();
	exit(0);
}
