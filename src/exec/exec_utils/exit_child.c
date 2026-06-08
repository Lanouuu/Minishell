/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_child.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 18:31:09 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/22 18:31:11 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_free_and_exit(t_child *data, t_shell *shell, int err)
{
	ft_free_strtab(data->env_tab);
	ft_free_strtab(data->paths);
	free(data->cmd_path);
	ft_close_exe_fd(data->outfile, data->infile);
	ft_close_pipe_fd(data->heredoc);
	ft_lstclear(&shell->env, &free);
	ft_cmd_lstclear(&shell->cmd);
	rl_clear_history();
	exit(err);
}

static void	ft_is_dir(t_child *data, t_shell *shell, char *arg, int *err)
{
	struct stat	buf;
	int			status;

	status = stat(arg, &buf);
	if (status == -1)
		ft_free_and_exit(data, shell, *err);
	if (S_ISDIR(buf.st_mode))
	{
		if (ft_strncmp(arg, "./", 2) == 0)
			ft_dir_errors(IS_DIR, arg, err);
		else if (ft_strncmp(arg, "/", 1) == 0)
			ft_dir_errors(IS_DIR, arg, err);
		else
			ft_cmd_errors(CMD_NOT_FOUND, arg, err);
	}
}

void	ft_exit_child(t_child *data, t_shell *shell, int err)
{
	if (shell->cmd->cmd_table)
		ft_is_dir(data, shell, shell->cmd->cmd_table[0], &err);
	ft_free_and_exit(data, shell, err);
}
