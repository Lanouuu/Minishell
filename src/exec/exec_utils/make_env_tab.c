/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_env_tab.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 14:42:47 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/18 14:42:51 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**ft_make_env_tab(t_list *env)
{
	char	**env_tab;
	int		size;
	int		i;

	i = 0;
	size = ft_lstsize(env);
	if (size == 0)
		return (NULL);
	env_tab = malloc(sizeof(char *) * (size + 1));
	if (!env_tab)
		return (NULL);
	while (env)
	{
		env_tab[i] = ft_strdup(env->content);
		if (!env_tab[i])
			return (ft_free_strtab(env_tab), NULL);
		env = env->next;
		i++;
	}
	env_tab[i] = NULL;
	return (env_tab);
}
