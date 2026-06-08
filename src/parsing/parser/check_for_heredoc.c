/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_for_heredoc.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/10 11:01:07 by jaung             #+#    #+#             */
/*   Updated: 2024/04/10 11:01:09 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_get_heredoc_content(t_cmd_list **cmd, char **content, char *line,
		int i)
{
	*content = ft_str_rejoin(*content, line);
	if (errno == ENOMEM)
		return (ft_free_tab(cmd, i), FAILURE);
	*content = ft_str_rejoin(*content, "\n");
	if (errno == ENOMEM)
		return (ft_free_tab(cmd, i), FAILURE);
	return (SUCCESS);
}

static int	ft_quit_heredoc(char *line, char *limiter)
{
	if (line == NULL || g_exit_status == 130 || (ft_strncmp(limiter, line,
				ft_strlen(limiter)) == 0 && line[ft_strlen(limiter)] == '\0'))
		return (TRUE);
	return (FALSE);
}

static int	ft_open_heredoc(t_cmd_list *cmd, int i)
{
	char	*line;
	char	*limiter;

	line = NULL;
	limiter = ft_strdup(cmd->file[i]);
	if (limiter == NULL)
		return (FAILURE);
	free(cmd->file[i]);
	cmd->file[i] = NULL;
	while (1)
	{
		line = readline("heredoc> ");
		if (ft_quit_heredoc(line, limiter) == TRUE)
			break ;
		if (ft_get_heredoc_content(&cmd, &cmd->file[i], line, i) == FAILURE)
			return (free(limiter), free(line), FAILURE);
		free(line);
	}
	if (cmd->file[i] == NULL)
	{
		cmd->file[i] = ft_calloc(1, sizeof(char *));
		if (cmd->file[i] == NULL)
			return (ft_free_tab(&cmd, i), free(limiter), free(line), FAILURE);
	}
	return (free(line), free(limiter), SUCCESS);
}

int	ft_manage_heredoc(t_cmd_list *cmd, int i)
{
	int	fd;

	fd = dup(STDIN_FILENO);
	if (fd == -1)
	{
		perror("dup");
		return (FAILURE);
	}
	signal(SIGINT, &ft_heredoc_sigint);
	if (ft_open_heredoc(cmd, i) == FAILURE)
		return (FAILURE);
	if (ft_dup_stdin(fd) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

int	ft_check_for_heredoc(t_cmd_list *cmd, t_list *args, t_shell shell)
{
	int	i;

	shell.nb_of_hdoc_to_open = ft_get_nb_of_heredoc_to_open(args);
	while (cmd != NULL && shell.nb_of_hdoc_to_open != 0)
	{
		if (cmd->file != NULL)
		{
			i = 0;
			while (cmd->file[i] != NULL)
			{
				if (cmd->file_mode[i] == 1 && cmd->file_type[i] == 0)
				{
					if (ft_manage_heredoc(cmd, i) == FAILURE)
						return (FAILURE);
					++shell.nb_hdoc_opended;
					if (ft_check_hdoc_break_condition(shell) == TRUE)
						return (SUCCESS);
				}
				++i;
			}
		}
		cmd = cmd->next;
	}
	return (SUCCESS);
}
