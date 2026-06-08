/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/09 10:25:31 by jaung             #+#    #+#             */
/*   Updated: 2023/11/24 13:51:01 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

int	ft_memcmp(const void	*s1, const void *s2, size_t n)
{
	unsigned char	*tab;
	unsigned char	*tab2;
	size_t			i;

	tab = (unsigned char *)s1;
	tab2 = (unsigned char *)s2;
	i = 0;
	if (n == 0)
		return (0);
	while (tab[i] == tab2[i] && i < n - 1)
		i++;
	return ((unsigned char)tab[i] - (unsigned char)tab2[i]);
}
