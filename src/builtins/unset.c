/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <ade-fran@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 17:29:18 by marvin            #+#    #+#             */
/*   Updated: 2024/04/08 17:29:20 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_search_node(t_list *env, char *arg)
{
	int		i;
	t_list	*temp;

	i = 0;
	temp = env;
	while (temp)
	{
		if (ft_strncmp(temp->content, arg, ft_strlen(arg)) == 0
			&& temp->content[ft_strlen(arg)] == '=')
			break ;
		temp = temp->next;
		i++;
	}
	if (i == ft_lstsize(env))
		return (-1);
	return (i);
}

static void	ft_unset_var(t_list **env, char *arg)
{
	int		i;
	t_list	*temp;
	t_list	*prev_node;
	t_list	*next_node;

	temp = *env;
	i = ft_search_node(*env, arg);
	if (i == -1)
		return ;
	if (i == 0)
	{
		*env = (*env)->next;
		return (ft_lstdelone(temp, &free));
	}
	while (temp && i > 1)
	{
		temp = temp->next;
		i--;
	}
	prev_node = temp;
	next_node = temp->next->next;
	temp = temp->next;
	ft_lstdelone(temp, &free);
	prev_node->next = next_node;
	return ;
}

int	ft_unset(t_list **env, char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		ft_unset_var(env, argv[i]);
		i++;
	}
	return (EXIT_SUCCESS);
}
