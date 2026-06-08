/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/12 16:50:23 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/12 16:50:25 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_clear_for_exit(t_shell *shell)
{
	ft_free_shell(shell);
	rl_clear_history();
}

static void	ft_multi_args_exit(t_shell *shell, char **argv, int *err)
{
	unsigned long	arg;

	arg = ft_atol(argv[1], err);
	if (*err)
		ft_exit_error(shell, argv[1]);
	if (ft_putstr_fd("minishell: exit: too many arguments\n", 2) == EXIT_FAILURE)
	{
		ft_clear_for_exit(shell);
		exit(EXIT_FAILURE);
	}
	shell->exit_status = 1;
	return ;
}

static void	ft_one_arg_exit(t_shell *shell, char *arg, int *err)
{
	shell->exit_status = ft_atol(arg, err);
	if (*err)
		ft_exit_error(shell, arg);
	if (shell->exit_status > 255)
		shell->exit_status %= 256;
}

int	ft_exit(t_shell *shell, char **argv)
{
	int	err;

	err = 0;
	if (ft_putstr_fd("exit\n", 1) == EXIT_FAILURE)
	{
		perror("exit: write");
		ft_free_shell(shell);
		rl_clear_history();
		exit(EXIT_FAILURE);
	}
	if (ft_tablen(argv) > 2)
	{
		ft_multi_args_exit(shell, argv, &err);
		return (1);
	}
	if (ft_tablen(argv) == 2)
		ft_one_arg_exit(shell, argv[1], &err);
	ft_free_shell(shell);
	rl_clear_history();
	exit(shell->exit_status);
}
