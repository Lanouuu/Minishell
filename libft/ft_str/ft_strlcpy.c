/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/08 13:34:24 by jaung             #+#    #+#             */
/*   Updated: 2023/11/23 12:07:41 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strlcpy(char *dest, const char *src, size_t size, size_t j)
{
	size_t	srclen;
	int		i;

	i = 0;
	srclen = ft_strlen(src);
	if (size == 0)
		return (NULL);
	if (!src)
		return (NULL);
	dest = malloc(size - j + 1);
	if (dest == NULL)
		return (NULL);
	if (size > 0)
	{
		while (j < srclen && j < size)
		{
			dest[i] = src[j];
			i++;
			j++;
		}
		dest[i] = '\0';
	}
	return (dest);
}
