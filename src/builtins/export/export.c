/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 14:00:30 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 14:00:31 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_display_env(t_list *env)
{
	while (env)
	{
		if (ft_putstr_fd("declare -x ", 1) == EXIT_FAILURE)
			return (perror("export: write"), EXIT_FAILURE);
		if (ft_putstr_fd(env->content, 1) == EXIT_FAILURE)
			return (perror("export: write"), EXIT_FAILURE);
		if (ft_putstr_fd("\n", 1) == EXIT_FAILURE)
			return (perror("export: write"), EXIT_FAILURE);
		env = env->next;
	}
	return (EXIT_SUCCESS);
}

int	ft_export(t_list **env, char **argv)
{
	int	i;
	int	exit_status;

	i = 1;
	exit_status = EXIT_SUCCESS;
	if (!argv[1])
		return (ft_display_env(*env));
	while (argv[i])
	{
		if (ft_check_format(argv[i]) == FMT_OK)
		{
			if (ft_manage_export(env, argv[i]) == EXIT_FAILURE)
				return (EXIT_FAILURE);
		}
		else if (ft_check_format(argv[i]) == FMT_ERR)
			exit_status = ft_export_err(argv[i], FMT_ERR);
		else if (ft_check_format(argv[i]) == FMT_EXIT
			&& exit_status != EXIT_FAILURE)
			exit_status = EXIT_SUCCESS;
		i++;
	}
	return (exit_status);
}
