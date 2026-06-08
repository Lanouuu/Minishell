/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   second_tokenization.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 12:49:45 by jaung             #+#    #+#             */
/*   Updated: 2024/04/25 12:49:47 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_get_word_after_space_index(char *content, int *i)
{
	while (content[*i] != '\0' && content[*i] != ' ')
		(*i)++;
	while (content[*i] != '\0' && content[*i] == ' ')
		(*i)++;
	return (*i);
}

static char	*ft_init_node_content(t_list *current, int *space, int *i,
		int nb_space)
{
	char	*str;
	int		j;

	j = *i;
	str = NULL;
	while (current->content[*i] != '\0' && current->content[*i] != ' ')
		(*i)++;
	if (current->content[*i] == ' ' && nb_space != 1)
		*space = 1;
	else if (nb_space == 1)
		*space = current->space;
	str = ft_strlcpy(str, current->content, *i, j);
	return (str);
}

static int	ft_init_new_node(t_list **current)
{
	t_list	*new;
	t_list	*temp;
	int		nb_space;
	int		i;

	new = NULL;
	i = 0;
	temp = new;
	nb_space = ft_get_nb_of_spaces((*current)->content);
	while (nb_space > 0)
	{
		new = ft_lstnew(NULL);
		if (new == MALLOC_FAIL)
			return (ft_lstclear(&temp, &free), FAILURE);
		i = ft_get_word_after_space_index((*current)->content, &i);
		new->content = ft_init_node_content(*current, &new->space, &i,
				nb_space);
		if (new->content == MALLOC_FAIL)
			return (free(new), ft_lstclear(&temp, &free), FAILURE);
		new->token = WORD_TOKEN;
		ft_lstadd_back(&temp, new);
		--nb_space;
	}
	ft_link_lists(&new, current, temp);
	return (SUCCESS);
}

static char	*ft_get_first_word(char *content, int *space)
{
	int		i;
	char	*str;
	int		j;

	i = 0;
	j = i;
	str = NULL;
	while (content[i] != '\0' && content[i] != ' ')
		i++;
	if (content[i] == ' ')
		*space = 1;
	str = ft_strlcpy(str, content, i, j);
	return (free(content), str);
}

int	ft_second_tokenization(t_list **args)
{
	t_list	*current;

	current = (*args);
	while (current->token != EOL_TOKEN)
	{
		if (current->token == WORD_TOKEN && current->to_expand == 1)
		{
			if (ft_init_new_node(&current) == FAILURE)
				return (FAILURE);
			current->content = ft_get_first_word(current->content,
					&current->space);
			if (errno == ENOMEM)
				return (FAILURE);
		}
		current = current->next;
	}
	return (SUCCESS);
}
