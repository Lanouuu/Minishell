/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/12 20:29:34 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/12 20:29:36 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_free_shell(t_shell *shell)
{
	ft_lstclear(&shell->env, &free);
	ft_cmd_lstclear(&shell->cmd);
}
