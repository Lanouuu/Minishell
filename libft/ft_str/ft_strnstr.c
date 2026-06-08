/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/07 17:43:56 by jaung             #+#    #+#             */
/*   Updated: 2023/11/23 12:11:32 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
#include <stdio.h>

size_t	ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (len == 0 || !big)
		return (0);
	while (little[j] && big[i + j] && i + j < len)
	{
		while (little[j] && big[i + j] && little[j] == big[i + j]
			&& i + j < len)
		{
			if (little[j + 1] == '\0')
				return (1);
			j++;
		}
		if (little[j + 1] == '\0')
			return (1);
		i++;
		j = 0;
	}
	return (0);
}
