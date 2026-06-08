/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 11:25:49 by jaung             #+#    #+#             */
/*   Updated: 2024/04/04 11:25:50 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_find_dollar(char content)
{
	if (content == '$')
		return (TRUE);
	return (FALSE);
}

char	*ft_get_var_value(t_list *env, char *to_expand)
{
	while (env != NULL)
	{
		if (ft_strncmp(to_expand, env->content, ft_strlen(to_expand)) == 0
			&& env->content[ft_strlen(to_expand)] == '=')
			return (env->content + ft_strlen(to_expand) + 1);
		env = env->next;
	}
	return (NULL);
}

char	*ft_copy_var_value(char *content, t_lexer *lexer, t_list *env)
{
	char	*to_expand;
	char	*var_value;

	to_expand = NULL;
	lexer->j = lexer->i + 1;
	++lexer->i;
	while (content[lexer->i] != '\0'
		&& ft_is_not_alnum(content[lexer->i]) == FALSE
		&& content[lexer->i] != '"')
		++lexer->i;
	to_expand = ft_strlcpy(to_expand, content, lexer->i, lexer->j);
	if (to_expand == MALLOC_FAIL)
		return (MALLOC_FAIL);
	var_value = ft_get_var_value(env, to_expand);
	if (var_value == NULL)
		var_value = ft_calloc(1, sizeof(char));
	if (var_value == NULL)
		return (free(to_expand), MALLOC_FAIL);
	lexer->expanded_var = ft_str_rejoin(lexer->expanded_var, var_value);
	if (lexer->expanded_var == MALLOC_FAIL)
		return (free(to_expand), ft_free_var_value(&var_value), MALLOC_FAIL);
	free(to_expand);
	ft_free_var_value(&var_value);
	return (lexer->expanded_var);
}

char	*ft_concatenate_char(char *s1, char c)
{
	char	*str;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	str = malloc(ft_strlen(s1) + 2);
	if (!str)
		return (NULL);
	if (s1)
	{
		while (s1[j])
			str[i++] = s1[j++];
		free(s1);
	}
	str[i++] = c;
	str[i] = '\0';
	return (str);
}

int	ft_is_quote_token(t_list *args)
{
	if (args->token == DOUBLE_QUOTE_TOKEN || args->token == SINGLE_QUOTE_TOKEN)
		return (TRUE);
	return (FALSE);
}
