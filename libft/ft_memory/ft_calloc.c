/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/10 13:09:38 by jaung             #+#    #+#             */
/*   Updated: 2023/11/24 13:43:44 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*tab;
	size_t			i;

	i = 0;
	if (nmemb != 0 && (nmemb * size) / nmemb != size)
		return (0);
	tab = malloc((nmemb * size));
	if (!tab)
		return (0);
	while (i < nmemb * size)
	{
		tab[i] = 0;
		i++;
	}
	return ((void *)tab);
}
