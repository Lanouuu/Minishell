/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_lexer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 12:26:49 by jaung             #+#    #+#             */
/*   Updated: 2024/04/17 12:26:50 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_init_lexer(t_lexer *lexer)
{
	lexer->i = 0;
	lexer->j = 0;
	lexer->line = NULL;
	lexer->expanded_var = NULL;
	lexer->args = NULL;
	return ;
}
