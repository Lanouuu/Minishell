/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_redirect_mode.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 12:11:40 by jaung             #+#    #+#             */
/*   Updated: 2024/04/18 12:11:41 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static void	ft_fill_files_mode(t_cmd_list *cmd, t_list *args, int *nb_heredoc)
{
	int	i;

	i = 0;
	while (args->token != PIPE_TOKEN && args->token != EOL_TOKEN)
	{
		if (args->token == R_IN_TOKEN || args->token == R_OUT_TOKEN)
		{
			if (ft_strlen(args->content) > 1)
			{
				if (args->token == R_IN_TOKEN)
					(*nb_heredoc)++;
				cmd->file_mode[i] = 1;
			}
			else
				cmd->file_mode[i] = 0;
			++i;
		}
		args = args->next;
	}
	return ;
}

void	ft_fill_redirect_mode(t_shell *shell, t_list *args, t_lexer *lexer)
{
	t_cmd_list	*temp;

	temp = shell->cmd;
	while (args->token != EOL_TOKEN)
	{
		if (temp->file_mode != NULL)
		{
			ft_fill_files_mode(temp, args, &shell->nb_heredoc);
		}
		while (args->token != PIPE_TOKEN && args->token != EOL_TOKEN)
			args = args->next;
		if (args->token == PIPE_TOKEN)
			args = args->next;
		temp = temp->next;
	}
	if (shell->nb_heredoc > 16)
	{
		if (write(2, MAX_HEREDOC_EXCEEDED, 48) == -1)
			perror("write");
		shell->exit_status = 2;
		ft_err_parsing_exit(shell, lexer);
	}
	shell->nb_heredoc = 0;
}
