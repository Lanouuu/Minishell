/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_table_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 18:03:48 by jaung             #+#    #+#             */
/*   Updated: 2024/04/15 18:03:49 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"

int	ft_join_not_spaced_file(t_list **args, t_cmd_list **new, int i)
{
	if ((*args)->content[0] == '<')
		(*new)->file_type[i] = 0;
	else if ((*args)->content[0] == '>')
		(*new)->file_type[i] = 1;
	if (ft_is_a_word((*args)->next) && (*args)->next->space == 0)
	{
		*args = (*args)->next;
		while (ft_is_a_word((*args)->next) && (*args)->space == 0)
		{
			(*new)->file[i] = ft_str_rejoin((*new)->file[i],
					(*args)->next->content);
			if (errno == ENOMEM)
				return (FAILURE);
			*args = (*args)->next;
		}
	}
	else
		*args = (*args)->next;
	return (SUCCESS);
}

int	ft_pass_all_files(t_list **args)
{
	while (*args != NULL && ft_is_file(*args) == TRUE)
	{
		if (ft_is_a_word((*args)->next) == TRUE)
			*args = (*args)->next;
		else if ((*args)->token != PIPE_TOKEN || (*args)->token != EOL_TOKEN)
			*args = (*args)->next;
		while (ft_is_a_word((*args)) == TRUE && (*args)->space == 0)
			*args = (*args)->next;
		if (ft_is_a_word((*args)) == TRUE)
			*args = (*args)->next;
	}
	return (SUCCESS);
}

int	ft_spaced_word(t_list *args)
{
	if (args->space == 1)
		return (TRUE);
	return (FALSE);
}

int	ft_is_a_word(t_list *args)
{
	if (args != NULL && args->token != EOL_TOKEN && args->token != PIPE_TOKEN
		&& args->token != R_IN_TOKEN && args->token != R_OUT_TOKEN)
		return (TRUE);
	return (FALSE);
}
