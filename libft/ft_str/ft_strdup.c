/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/10 13:27:39 by jaung             #+#    #+#             */
/*   Updated: 2023/11/23 12:40:34 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strdup(const char *s)
{
	unsigned char	*str;
	size_t			slen;
	size_t			i;

	i = 0;
	if (s == NULL)
		return (NULL);
	slen = ft_strlen(s);
	str = malloc(slen + 1 * sizeof(unsigned char));
	if (!str)
		return (0);
	while (i < slen)
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return ((char *)str);
}
