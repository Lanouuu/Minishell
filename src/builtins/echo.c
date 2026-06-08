/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 19:04:50 by ade-fran          #+#    #+#             */
/*   Updated: 2024/04/04 19:04:52 by ade-fran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_check_option(char **option)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	while (option[i])
	{
		if (option[i][j] != '-')
			return (i);
		j++;
		while (option[i][j])
		{
			if (option[i][j] != 'n')
				return (i);
			j++;
		}
		i++;
		j = 0;
	}
	return (i);
}

static int	ft_manage_echo(char **argv, int i)
{
	if (ft_putstr_fd(argv[i], 1) == EXIT_FAILURE)
		return (perror("echo: write"), EXIT_FAILURE);
	if (argv[i + 1])
	{
		if (ft_putstr_fd(" ", 1) == EXIT_FAILURE)
			return (perror("echo: write"), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	ft_echo(char **argv)
{
	int	i;
	int	flag;

	i = 1;
	flag = 0;
	if (!argv)
		return (EXIT_FAILURE);
	if (argv[1])
	{
		i = ft_check_option(argv);
		if (i > 1)
			flag = 1;
	}
	while (argv[i])
	{
		if (ft_manage_echo(argv, i) == EXIT_FAILURE)
			return (EXIT_FAILURE);
		i++;
	}
	if (!flag)
	{
		if (ft_putstr_fd("\n", 1) == EXIT_FAILURE)
			return (perror("echo: write"), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
