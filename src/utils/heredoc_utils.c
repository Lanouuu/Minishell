/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/17 17:19:22 by jaung             #+#    #+#             */
/*   Updated: 2024/05/17 17:19:24 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

void	ft_free_tab(t_cmd_list **cmd, int i)
{
	while ((*cmd)->file[i + 1] != NULL)
	{
		free((*cmd)->file[i]);
		(*cmd)->file[i] = NULL;
		++i;
	}
	free((*cmd)->file[i]);
	(*cmd)->file[i] = NULL;
}

int	ft_dup_stdin(int fd)
{
	if (dup2(fd, STDIN_FILENO) == -1)
	{
		close(fd);
		perror("dup2");
		return (FAILURE);
	}
	close(fd);
	return (SUCCESS);
}

int	ft_get_nb_of_heredoc_to_open(t_list *args)
{
	int	nb_heredoc_to_open;

	nb_heredoc_to_open = 0;
	if (args != NULL)
	{
		while (args->token != EOL_TOKEN)
		{
			if (args->err == 1)
				break ;
			if (args->token == R_IN_TOKEN && ft_strlen(args->content) > 1)
				++nb_heredoc_to_open;
			args = args->next;
		}
	}
	return (nb_heredoc_to_open);
}

int	ft_check_hdoc_break_condition(t_shell shell)
{
	if (g_exit_status == 130
		|| shell.nb_hdoc_opended == shell.nb_of_hdoc_to_open)
		return (TRUE);
	return (FALSE);
}
