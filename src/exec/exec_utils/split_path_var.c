/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 14:30:53 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/18 14:30:55 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*ft_search_path_line(char **env)
{
	int	i;

	i = 0;
	if (!env)
		return (NULL);
	while (env[i])
	{
		if (ft_strncmp("PATH=", env[i], 5) == 0)
			return (&env[i][5]);
		i++;
	}
	return (NULL);
}

char	**ft_split_path_var(char **env)
{
	char	**paths;
	char	*path_line;
	int		err;

	err = 0;
	path_line = ft_search_path_line(env);
	if (!path_line)
		return (NULL);
	paths = ft_split(path_line, ':', &err);
	if (!paths)
		return (ft_exec_errors(SPLIT_ENV), NULL);
	return (paths);
}
