/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_commands_table.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/02 11:51:23 by jaung             #+#    #+#             */
/*   Updated: 2024/04/02 11:51:24 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

static int	ft_fill_file_table(t_cmd_list *new, t_list *args)
{
	int	i;

	i = 0;
	if (new->file != NULL)
	{
		while (args->token != PIPE_TOKEN && args->token != EOL_TOKEN)
		{
			if (args->token == R_IN_TOKEN || args->token == R_OUT_TOKEN)
			{
				if (ft_is_a_word(args->next) && args->next->content != NULL)
					new->file[i] = ft_strdup(args->next->content);
				else
					new->file[i] = ft_strdup("\0");
				if (new->file[i] == MALLOC_FAIL)
					return (FAILURE);
				if (ft_join_not_spaced_file(&args, &new, i) == FAILURE)
					return (FAILURE);
				++i;
			}
			else
				args = args->next;
		}
		new->file[i] = NULL;
	}
	return (SUCCESS);
}

static int	ft_fill_cmd_table(t_cmd_list *new, t_list **args, int *i)
{
	if (ft_is_a_word(*args) == TRUE && !ft_spaced_word(*args)
		&& (*args)->content)
	{
		if (ft_concatenate_not_spaced_word(args, &new, i) == FAILURE)
			return (FAILURE);
	}
	else if (ft_is_a_word(*args) && (*args)->content != NULL)
	{
		new->cmd_table[*i] = ft_strdup((*args)->content);
		if (errno == ENOMEM)
			return (FAILURE);
		*args = (*args)->next;
		(*i)++;
	}
	return (SUCCESS);
}

static int	ft_init_cmd_table(t_cmd_list *new, t_list *args)
{
	int	i;

	i = 0;
	if (new->cmd_table != NULL)
	{
		while (args && args->token != PIPE_TOKEN && args->token != EOL_TOKEN)
		{
			if (args->token == R_IN_TOKEN || args->token == R_OUT_TOKEN)
			{
				ft_pass_all_files(&args);
			}
			if (ft_is_a_word(args) && args->content != NULL)
			{
				if (ft_fill_cmd_table(new, &args, &i) == FAILURE)
					return (FAILURE);
			}
			else if (args != NULL && ft_is_a_word(args) == TRUE)
				args = args->next;
		}
		new->cmd_table[i] = NULL;
	}
	return (SUCCESS);
}

int	ft_fill_struct_commands(t_shell *shell, t_list *args)
{
	t_cmd_list	*new;

	new = NULL;
	while (args->token != EOL_TOKEN)
	{
		new = ft_cmd_lstnew();
		if (new == NULL)
			return (ft_cmd_lstclear(&new), FAILURE);
		if (ft_init_commands_struct(new, args) == FAILURE)
			return (ft_cmd_lstclear(&new), FAILURE);
		if (ft_fill_file_table(new, args) == FAILURE)
			return (ft_cmd_lstclear(&new), FAILURE);
		if (ft_init_cmd_table(new, args) == FAILURE)
			return (ft_cmd_lstclear(&new), FAILURE);
		while (args->token != PIPE_TOKEN && args->token != EOL_TOKEN)
			args = args->next;
		if (args->token == PIPE_TOKEN)
			args = args->next;
		ft_cmd_lstadd_back(&shell->cmd, new);
	}
	return (SUCCESS);
}
