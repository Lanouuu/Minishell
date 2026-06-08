/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/16 11:22:24 by jaung             #+#    #+#             */
/*   Updated: 2023/12/25 13:57:03 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
#include <stdio.h>

static int	ft_countword(char const *s, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c)
		{
			count++;
			while (s[i + 1] && s[i] != c)
				i++;
		}
		i++;
	}
	return (count);
}

static char	*ft_fillword(char const *s, char c, size_t *n)
{
	char	*str;
	size_t	i;
	size_t	l;

	i = 0;
	l = 0;
	while (s[*n] && s[*n] == c)
		(*n)++;
	while (s[l + *n] && s[l + *n] != c)
		l++;
	str = malloc ((l + 1) * sizeof(char));
	if (!str)
		return (NULL);
	while (s[*n] && i < l)
	{
		str[i] = s[*n];
		i++;
		(*n)++;
	}
	str[i] = '\0';
	return (str);
}

static void	free_str(char **str, int i)
{
	while (i >= 0)
		free(str[i--]);
	free (str);
}

char	**ft_split(char const *s, char c, int *err)
{
	char		**str;
	int			i;
	size_t		n;

	i = 0;
	n = 0;
	if (!s)
		return (NULL);
	str = malloc ((ft_countword(s, c) + 1) * sizeof(char *));
	if (!str)
	{
		(*err)++;
		return (NULL);
	}
	while (i < ft_countword(s, c))
	{
		str[i++] = ft_fillword(s, c, &n);
		if (!str)
		{
			(*err)++;
			return (free_str(str, i - 1), NULL);
		}
	}
	str[i] = NULL;
	return (str);
}
