/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_for_stdin_redirection.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 17:14:21 by jaung             #+#    #+#             */
/*   Updated: 2024/04/30 17:14:22 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_stdin_is_last_redirection(t_cmd_list *temp, int i)
{
	if (ft_strcmp(temp->file[i], "/dev/stdin") == 0 && temp->file_mode[i] == 0)
		return (TRUE);
	return (FALSE);
}

static void	ft_get_last_infile(t_cmd_list *temp, int *i, int *j)
{
	while (temp->file && temp->file[*j] != NULL)
	{
		if (temp->file_type[*j] == 0 && temp->file_mode[*j] == 0)
			*i = *j;
		(*j)++;
	}
}

int	ft_check_for_stdin_redirection(t_shell *shell)
{
	t_cmd_list	*temp;
	int			i;
	int			j;

	temp = shell->cmd;
	while (temp != NULL)
	{
		j = 0;
		i = -1;
		ft_get_last_infile(temp, &i, &j);
		if (i != -1)
		{
			if (ft_stdin_is_last_redirection(temp, i) == TRUE)
			{
				if (ft_realloc_all_file_tab(&temp, i, j) == FAILURE)
					return (FAILURE);
				break ;
			}
		}
		temp = temp->next;
	}
	return (SUCCESS);
}
