/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenization.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 15:20:29 by jaung             #+#    #+#             */
/*   Updated: 2024/03/28 15:20:30 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

t_list	*ft_tokenization(char *line, int token, int i, int j)
{
	t_list	*copy;

	copy = ft_lstnew(NULL);
	if (copy == MALLOC_FAIL)
		return (free(copy), MALLOC_FAIL);
	copy->content = ft_strlcpy(copy->content, line, i, j);
	if (copy->content == MALLOC_FAIL)
		return (ft_lstclear(&copy, &free), MALLOC_FAIL);
	if (line[i] == ' ')
		copy->space = 1;
	copy->token = token;
	return (copy);
}
