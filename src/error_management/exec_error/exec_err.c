/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_err.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 18:01:00 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/30 18:01:04 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exec_errors(int err)
{
	if (err == SPLIT_ENV)
		return (perror("split Envp Path"));
	if (err == SEARCH_PATH)
		return (perror("search Path"));
	if (err == PIPE_ERR)
		return (perror("minishell: pipe"));
	if (err == FORK_ERR)
		return (perror("minishell: fork"));
	if (err == EXEC_ERR)
		return (perror("minishell: execve"));
	if (err == DUP_ERR)
		return (perror("minishell: dup"));
}

void	ft_cmd_errors(int error, char *arg, int *err)
{
	if (error == CMD_NOT_FOUND)
	{
		*err = CMD_NOT_FOUND;
		if (ft_putstr_fd(arg, 2) == EXIT_FAILURE)
			return (perror("err: write"));
		if (ft_putstr_fd(": command not found\n", 2) == EXIT_FAILURE)
			return (perror("err: write"));
	}
	if (error == CMD_ACCESS)
	{
		*err = CMD_NOT_FOUND;
		if (ft_putstr_fd("minishell: ", 2) == EXIT_FAILURE)
			return (perror("err: write"));
		perror(arg);
	}
	if (error == PERM_DENIED)
	{
		*err = PERM_DENIED;
		if (ft_putstr_fd("minishell: ", 2) == EXIT_FAILURE)
			return (perror("err: write"));
		perror(arg);
	}
}

void	ft_dir_errors(int error, char *arg, int *err)
{
	if (error == IS_DIR)
	{
		*err = PERM_DENIED;
		if (ft_putstr_fd("minishell: ", 2) == EXIT_FAILURE)
			return (perror("err: write"));
		if (ft_putstr_fd(arg, 2) == EXIT_FAILURE)
			return (perror("err: write"));
		if (ft_putstr_fd(" : Is a directory\n", 2) == EXIT_FAILURE)
			return (perror("err: write"));
	}
}

void	ft_file_errors(char *file)
{
	if (ft_putstr_fd("minishell: ", 2) == EXIT_FAILURE)
		return (perror("err: write"));
	return (perror(file));
}
