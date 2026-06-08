/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/26 12:15:57 by jaung             #+#    #+#             */
/*   Updated: 2024/03/26 12:15:59 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static void	ft_check_space(char *line, int *i)
{
	while ((line[*i] >= 9 && line[*i] <= 13) || line[*i] == 32)
		(*i)++;
}

t_list	*ft_lexer(char *line)
{
	t_list	*args;
	t_list	*copy;
	int		token;
	int		i;
	int		j;

	i = 0;
	args = NULL;
	while (line[i] != 0)
	{
		ft_check_space(line, &i);
		j = i;
		token = ft_get_token(line, &i);
		if (token == -1)
			break ;
		copy = ft_tokenization(line, token, i, j);
		if (copy == MALLOC_FAIL)
			return (ft_lstclear(&args, &free), MALLOC_FAIL);
		ft_lstadd_back(&args, copy);
	}
	j = i;
	copy = ft_tokenization(line, EOL_TOKEN, i, j);
	if (copy == MALLOC_FAIL)
		return (ft_lstclear(&args, &free), MALLOC_FAIL);
	return (ft_lstadd_back(&args, copy), args);
}
