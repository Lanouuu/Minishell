/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_readline.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 11:55:10 by jaung             #+#    #+#             */
/*   Updated: 2024/04/17 11:55:11 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_readline(t_shell *shell, t_lexer *lexer)
{
	lexer->line = readline("minishell> ");
	if (lexer->line == NULL || errno == ENOMEM)
	{
		ft_check_g_exit_status_value(shell);
		ft_free_line(&lexer->line);
		ft_free_shell(shell);
		rl_clear_history();
		if (ft_putstr_fd("exit\n", 1) == EXIT_FAILURE)
		{
			shell->exit_status = 1;
			return (perror("write"), FAILURE);
		}
		exit(shell->exit_status);
	}
	return (SUCCESS);
}
