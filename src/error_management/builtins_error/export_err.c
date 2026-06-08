/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_err.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/29 14:59:03 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/29 14:59:05 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_export_err(char *arg, int err)
{
	if (err == MALLOC_ERR)
		perror("export");
	if (err == FMT_ERR)
	{
		if (ft_putstr_fd("minishell: export: '", 2) == EXIT_FAILURE)
			return (perror("export err"), EXIT_FAILURE);
		if (ft_putstr_fd(arg, 2) == EXIT_FAILURE)
			return (perror("export err"), EXIT_FAILURE);
		if (ft_putstr_fd("': not a valid identifier\n", 2) == EXIT_FAILURE)
			return (perror("export err"), EXIT_FAILURE);
	}
	return (EXIT_FAILURE);
}
