/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/26 17:00:42 by jaung             #+#    #+#             */
/*   Updated: 2024/04/26 17:00:44 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_parsing(t_shell *shell, t_lexer *lexer)
{
	lexer->args = ft_lexer(lexer->line);
	if (lexer->args == NULL)
		return (ft_err_parsing_exit(shell, lexer));
	add_history(lexer->line);
	ft_free_line(&lexer->line);
	shell->err = ft_parser(lexer->args);
	if (ft_check_for_expand(lexer->args, lexer, shell) == FAILURE)
		return (ft_err_parsing_exit(shell, lexer));
	if (shell->err == SUCCESS)
	{
		if (ft_second_tokenization(&lexer->args) == FAILURE)
			return (ft_err_parsing_exit(shell, lexer));
	}
	if (ft_fill_struct_commands(shell, lexer->args) == FAILURE)
		return (ft_err_parsing_exit(shell, lexer));
	ft_fill_redirect_mode(shell, lexer->args, lexer);
	if (shell->err != SUCCESS)
		ft_parser_error(shell->err);
	if (ft_check_for_heredoc(shell->cmd, lexer->args, *shell) == FAILURE)
		return (ft_err_parsing_exit(shell, lexer));
	if (shell->err != SUCCESS)
		return (ft_err_parsing_exit(shell, lexer));
	return (SUCCESS);
}
