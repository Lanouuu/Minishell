/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 12:33:07 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 12:33:08 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

t_list	*ft_get_env(char **envp)
{
	t_list	*env;
	t_list	*node;
	int		i;

	i = 0;
	env = NULL;
	node = NULL;
	if (envp == NULL || *envp == NULL)
		return (NULL);
	while (envp[i])
	{
		node = ft_lstnew(NULL);
		if (node == NULL)
			return (ft_lstclear(&env, &free), MALLOC_FAIL);
		node->content = ft_strdup(envp[i]);
		if (node->content == MALLOC_FAIL)
			return (ft_lstclear(&env, &free), MALLOC_FAIL);
		ft_lstadd_back(&env, node);
		++i;
	}
	return (env);
}
