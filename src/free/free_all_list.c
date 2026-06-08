/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all_list.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 12:12:35 by jaung             #+#    #+#             */
/*   Updated: 2024/04/17 12:12:36 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_free_all_list(t_shell *shell, t_lexer *lexer)
{
	ft_cmd_lstclear(&shell->cmd);
	ft_lstclear(&lexer->args, &free);
}
