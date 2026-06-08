/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/29 17:33:22 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/29 17:33:23 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_check_sign(char *str, long *sign, long *i)
{
	if ((str[*i] && str[*i] == 43) || str[*i] == 45)
	{
		if (str[*i] == 45)
			*sign = -1;
		(*i)++;
	}
}

unsigned long	ft_atol(char *str, int *err)
{
	long	i;
	long	result;
	long	sign;
	long	prev_result;

	i = 0;
	sign = 1;
	result = 0;
	if (!str)
	{
		return (0);
	}
	ft_check_sign(str, &sign, &i);
	while (str[i] && str[i] >= 48 && str[i] <= 57)
	{
		prev_result = result;
		result = result * 10 + str[i] - '0';
		if (result / 10 != prev_result)
			*err = 1;
		i++;
	}
	if (str[i])
		*err = 1;
	return (result * sign);
}
