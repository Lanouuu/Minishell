/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/25 15:24:22 by jaung             #+#    #+#             */
/*   Updated: 2024/04/25 15:24:24 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_is_file(t_list *args)
{
	if (args->token == R_IN_TOKEN || args->token == R_OUT_TOKEN)
		return (TRUE);
	return (FALSE);
}

int	ft_is_not_alnum(char c)
{
	if ((c >= 32 && c <= 33) || (c >= 35 && c <= 47) || (c >= 58 && c <= 59)
		|| c == 61 || (c >= 63 && c <= 64) || (c >= 91 && c <= 94) || c == 96
		|| c == 123 || (c >= 125 && c <= 126))
		return (TRUE);
	return (FALSE);
}
