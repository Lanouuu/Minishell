/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_one_builtins.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 18:20:21 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/16 18:20:24 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_close_builtins_fd(int outfile, int cpy_stdout)
{
	if (outfile != -1)
		close(outfile);
	if (cpy_stdout != -1)
		close(cpy_stdout);
}

static void	ft_exit_builtins(int outfile, int cpy_stdout)
{
	ft_exec_errors(DUP_ERR);
	ft_close_builtins_fd(outfile, cpy_stdout);
	return ;
}

static int	ft_do_dup(int *outfile, int *cpy_stdout)
{
	if (*outfile != -1)
	{
		*cpy_stdout = dup(STDOUT_FILENO);
		if (*cpy_stdout == -1)
			return (EXIT_FAILURE);
		if (dup2(*outfile, STDOUT_FILENO) == -1)
			return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	ft_exec_one_builtins(t_shell *shell)
{
	int	outfile;
	int	cpy_stdout;

	outfile = -1;
	cpy_stdout = -1;
	if (ft_builtins_files(shell->cmd, &outfile) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	if (ft_do_dup(&outfile, &cpy_stdout) == EXIT_FAILURE)
		return (ft_exit_builtins(outfile, cpy_stdout), EXIT_FAILURE);
	if (ft_do_builtins(shell, shell->cmd->cmd_table) == EXIT_FAILURE)
	{
		if (outfile != -1)
		{
			if (dup2(cpy_stdout, STDOUT_FILENO) == -1)
				return (ft_exit_builtins(outfile, cpy_stdout), EXIT_FAILURE);
		}
		return (ft_close_builtins_fd(outfile, cpy_stdout), EXIT_FAILURE);
	}
	if (outfile != -1)
	{
		if (dup2(cpy_stdout, STDOUT_FILENO) == -1)
			return (ft_exit_builtins(outfile, cpy_stdout), EXIT_FAILURE);
	}
	return (ft_close_builtins_fd(outfile, cpy_stdout), EXIT_SUCCESS);
}
