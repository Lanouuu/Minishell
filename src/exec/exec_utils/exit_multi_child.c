/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_multi_child.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/22 19:20:38 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/22 19:20:39 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_free_and_exit(t_child *data, t_shell *shell, int pipefd[2])
{
	int	err;

	err = shell->err;
	ft_free_strtab(data->env_tab);
	ft_free_strtab(data->paths);
	free(data->cmd_path);
	ft_close_exe_fd(data->outfile, data->infile);
	ft_close_pipe_fd(data->heredoc);
	ft_close_pipe_fd(pipefd);
	ft_lstclear(&shell->env, &free);
	ft_cmd_lstclear(&shell->cmd);
	rl_clear_history();
	exit(err);
}

static void	ft_is_dir(t_child *data, t_shell *shell, char *arg, int pipefd[2])
{
	struct stat	buf;
	int			status;

	status = stat(arg, &buf);
	if (status == -1)
		ft_free_and_exit(data, shell, pipefd);
	if (S_ISDIR(buf.st_mode))
	{
		if (ft_strncmp(arg, "./", 2) == 0)
			ft_dir_errors(IS_DIR, arg, &shell->err);
		else if (ft_strncmp(arg, "/", 1) == 0)
			ft_dir_errors(IS_DIR, arg, &shell->err);
		else
			ft_cmd_errors(CMD_NOT_FOUND, arg, &shell->err);
	}
}

void	ft_exit_multi_child(t_child *data, t_shell *shell,
		t_cmd_list *cmd_list, int pipefd[2])
{
	ft_is_dir(data, shell, cmd_list->cmd_table[0], pipefd);
	ft_free_and_exit(data, shell, pipefd);
}
