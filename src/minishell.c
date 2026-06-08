/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/26 17:05:52 by jaung             #+#    #+#             */
/*   Updated: 2024/04/26 17:05:54 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_manage_redirection(t_shell *shell)
{
	if (ft_check_for_stdin_redirection(shell) == FAILURE)
		return (FAILURE);
	if (ft_check_for_stdout_redirection(shell) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

static void	ft_update_variables(t_shell *shell)
{
	shell->exit_status = 2;
	shell->err = SUCCESS;
}

void	ft_minishell(t_shell *shell, t_lexer lexer)
{
	while (1)
	{
		ft_signals_handler();
		errno = 0;
		if (ft_readline(shell, &lexer) == SUCCESS)
		{
			ft_check_g_exit_status_value(shell);
			if (lexer.line[0] != '\0')
			{
				if (ft_parsing(shell, &lexer) == SUCCESS)
				{
					ft_lstclear(&lexer.args, &free);
					if (ft_manage_redirection(shell) == FAILURE)
						ft_err_parsing_exit(shell, &lexer);
					if (g_exit_status != 130)
						shell->exit_status = ft_manage_exec(shell);
					ft_free_all_list(shell, &lexer);
				}
				else
					ft_update_variables(shell);
			}
			else
				ft_free_line(&lexer.line);
		}
	}
}
