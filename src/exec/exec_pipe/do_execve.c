/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_execve.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/26 15:34:51 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/26 15:34:53 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_do_execve(t_shell *shell, t_child *data, t_cmd_list *cmd_list, int *err)
{
	data->env_tab = ft_make_env_tab(shell->env);
	if (!data->env_tab)
		return (EXIT_FAILURE);
	data->paths = ft_split_path_var(data->env_tab);
	if (!data->paths)
		return (EXIT_FAILURE);
	data->cmd_path = ft_search_path(data->paths, cmd_list->cmd_table[0], err);
	if (!data->cmd_path)
		return (EXIT_FAILURE);
	if (execve(data->cmd_path, cmd_list->cmd_table, data->env_tab) == -1)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
