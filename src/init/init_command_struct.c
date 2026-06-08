/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_command_struct.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 12:27:34 by jaung             #+#    #+#             */
/*   Updated: 2024/04/17 12:27:35 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_malloc_file_table(t_cmd_list *cmd, int nb_file)
{
	cmd->file = ft_calloc((nb_file + 1), sizeof(char *));
	if (cmd->file == MALLOC_FAIL)
		return (FAILURE);
	cmd->file_mode = ft_calloc(nb_file, sizeof(int));
	if (cmd->file_mode == MALLOC_FAIL)
		return (FAILURE);
	cmd->file_type = ft_calloc(nb_file, sizeof(int));
	if (cmd->file_type == MALLOC_FAIL)
		return (FAILURE);
	return (SUCCESS);
}

static void	ft_get_malloc_size(t_list *args, int *nb_file, int *nb_word)
{
	while (args && args->token != PIPE_TOKEN && args->token != EOL_TOKEN)
	{
		if (args->token == R_IN_TOKEN || args->token == R_OUT_TOKEN)
		{
			(*nb_file)++;
			args = args->next;
			if (ft_is_a_word(args))
				args = args->next;
		}
		else if (ft_is_a_word(args) && args->content != NULL)
		{
			while (args->space == 0 && ft_is_a_word(args))
				args = args->next;
			(*nb_word)++;
			if (ft_is_a_word(args))
				args = args->next;
		}
		else if (ft_is_a_word(args) && args->content == NULL)
			args = args->next;
	}
}

int	ft_init_commands_struct(t_cmd_list *cmd, t_list *args)
{
	int	nb_file;
	int	nb_word;

	nb_file = 0;
	nb_word = 0;
	ft_get_malloc_size(args, &nb_file, &nb_word);
	if (nb_word != 0)
	{
		cmd->cmd_table = ft_calloc((nb_word + 1), sizeof(char *));
		if (cmd->cmd_table == MALLOC_FAIL)
			return (FAILURE);
	}
	if (nb_file != 0)
	{
		if (ft_malloc_file_table(cmd, nb_file) == FAILURE)
			return (FAILURE);
	}
	return (SUCCESS);
}
