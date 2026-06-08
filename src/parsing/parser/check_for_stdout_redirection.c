/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_for_stdout_redirection.c                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 18:00:31 by jaung             #+#    #+#             */
/*   Updated: 2024/04/30 18:00:38 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_stdout_is_last_redirection(t_cmd_list *temp, int i)
{
	if (ft_strcmp(temp->file[i], "/dev/stdout") == 0)
		return (TRUE);
	return (FALSE);
}

static void	ft_get_last_outfile(t_cmd_list *temp, int *i, int *j)
{
	while (temp->file && temp->file[*j] != NULL)
	{
		if (temp->file_type[*j] == 1)
			*i = *j;
		(*j)++;
	}
}

int	ft_check_for_stdout_redirection(t_shell *shell)
{
	t_cmd_list	*temp;
	int			i;
	int			j;

	temp = shell->cmd;
	while (temp != NULL)
	{
		j = 0;
		i = -1;
		ft_get_last_outfile(temp, &i, &j);
		if (i != -1)
		{
			if (ft_stdout_is_last_redirection(temp, i) == TRUE)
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
