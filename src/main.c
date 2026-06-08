/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 13:08:23 by jaung             #+#    #+#             */
/*   Updated: 2024/03/27 13:08:25 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	g_exit_status = 0;

int	main(int ac, char **av, char **envp)
{
	t_shell	shell;
	t_lexer	lexer;

	(void)av;
	if (isatty(0) == FALSE)
	{
		perror("isatty");
		return (1);
	}
	if (ac > 1)
	{
		if (ft_putstr_fd("Error\ntoo many arguments\n", 2) == EXIT_FAILURE)
			perror("Write");
		return (1);
	}
	ft_init_shell(&shell, envp);
	ft_init_lexer(&lexer);
	ft_minishell(&shell, lexer);
	ft_free_shell(&shell);
	return (shell.exit_status);
}
