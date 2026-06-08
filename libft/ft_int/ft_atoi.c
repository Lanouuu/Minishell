/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/07 12:57:29 by jaung             #+#    #+#             */
/*   Updated: 2023/11/23 12:38:01 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

int	ft_atoi(const char *nptr, int *error)
{
	int		i;
	int		s;
	ssize_t	num;

	i = 0;
	s = 1;
	num = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if ((nptr[i] == '-' || nptr[i] == '+') && nptr[i + 1])
	{
		if (nptr[i] == '-')
			s = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		num = num * 10 + (nptr[i] - '0');
		if ((s == 1 && num > LONG_MAX) || (s == -1 && num * s < LONG_MIN))
			*error = 1;
		i++;
	}
	if (nptr[i])
		*error = 1;
	return (num * s);
}
