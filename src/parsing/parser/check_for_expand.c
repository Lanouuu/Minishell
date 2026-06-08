/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_for_expand.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 11:53:51 by jaung             #+#    #+#             */
/*   Updated: 2024/03/29 11:53:52 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

char	*ft_remove_single_quote(char *content)
{
	int		i;
	char	*copy;

	i = 0;
	copy = NULL;
	while (content[i] != '\0')
	{
		if (content[i] != '\'')
		{
			copy = ft_concatenate_char(copy, content[i]);
			if (copy == MALLOC_FAIL)
				return (free(copy), free(content), MALLOC_FAIL);
		}
		++i;
	}
	return (free(content), copy);
}

int	ft_check_for_expand(t_list *args, t_lexer *lexer, t_shell *shell)
{
	while (args != NULL)
	{
		if (args->token == WORD_TOKEN || args->token == DOUBLE_QUOTE_TOKEN)
		{
			lexer->i = 0;
			lexer->j = 0;
			args->content = ft_expand(args->content, lexer, shell, args);
			if (errno == ENOMEM)
				return (FAILURE);
			if (args->content == NULL && ft_is_quote_token(args) == TRUE)
			{
				args->content = ft_calloc(1, sizeof(char));
				if (args->content == NULL)
					return (FAILURE);
			}
		}
		else if (args->token == SINGLE_QUOTE_TOKEN)
		{
			args->content = ft_remove_single_quote(args->content);
			if (errno == ENOMEM)
				return (FAILURE);
		}
		args = args->next;
	}
	return (SUCCESS);
}
