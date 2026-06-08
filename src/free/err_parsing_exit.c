/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   err_parsing_exit.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 15:39:06 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/30 15:39:08 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_err_parsing_exit(t_shell *shell, t_lexer *lexer)
{
	ft_free_line(&lexer->line);
	ft_free_all_list(shell, lexer);
	if (errno != 0)
	{
		if (ft_putstr_fd(strerror(errno), 2) == EXIT_FAILURE)
			perror("write");
		if (ft_putstr_fd("\n", 2) == EXIT_FAILURE)
			perror("write");
		errno = 0;
	}
	return (FAILURE);
}
