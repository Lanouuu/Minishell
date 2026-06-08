/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/15 15:08:27 by jaung             #+#    #+#             */
/*   Updated: 2023/11/23 12:38:13 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static int	intlen(int c)
{
	int	i;

	i = 0;
	while (c != 0)
	{
		c = c / 10;
		i++;
	}
	return (i);
}

static char	*ft_malloc(long int m, int size)
{
	char	*str;

	if (m <= 0)
	{
		str = malloc (size + 2);
		if (!str)
			return (0);
		str[0] = '-';
		str[size + 1] = '\0';
	}
	else
	{
		str = malloc (size + 1);
		if (!str)
			return (0);
		str[size] = '\0';
	}
	return (str);
}

static char	*ft_fillstr(int sign, long int m, int size, char *str)
{
	if (sign == 0)
	{
		while (m != 0)
		{
			size --;
			str[size] = m % 10 + '0';
			m = m / 10;
		}
	}
	else
	{
		while (m != 0)
		{
			str[size] = m % 10 + '0';
			m = m / 10;
			size--;
		}
	}
	return (str);
}

char	*ft_itoa(int n)
{
	long int	m;
	char		*str;
	int			i;
	int			sign;

	sign = 0;
	m = n;
	i = intlen(m);
	str = ft_malloc(m, i);
	if (!str)
		return (0);
	if (m <= 0)
	{
		m = -m;
		sign = 1;
	}
	if (m == 0)
		str[0] = 0 + '0';
	str = ft_fillstr(sign, m, i, str);
	return (str);
}
