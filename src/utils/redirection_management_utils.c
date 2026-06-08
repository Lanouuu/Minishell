/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_management_utils.c                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/15 17:59:27 by jaung             #+#    #+#             */
/*   Updated: 2024/05/15 17:59:29 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <minishell.h>

int	*ft_realloc_file_mode(int *file_mode, int i, int j)
{
	int	index;
	int	index2;
	int	*new_tab;

	index = 0;
	index2 = 0;
	new_tab = ft_calloc((j - 1), sizeof(int));
	if (new_tab == MALLOC_FAIL)
		return (free(file_mode), NULL);
	while (index2 < j)
	{
		if (index2 != i)
		{
			new_tab[index] = file_mode[index2];
			++index;
			++index2;
		}
		else
			++index2;
	}
	free(file_mode);
	return (new_tab);
}

char	**ft_realloc_file_tab(char **file, int i, int j)
{
	int		index;
	int		index2;
	char	**new_tab;

	index = 0;
	index2 = 0;
	new_tab = ft_calloc((j), sizeof(char *));
	if (new_tab == MALLOC_FAIL)
		return (ft_free_strtab(file), NULL);
	while (index2 < j)
	{
		if (index2 != i)
		{
			new_tab[index] = ft_strdup(file[index2]);
			if (new_tab[index] == MALLOC_FAIL)
				return (ft_free_strtab(new_tab), ft_free_strtab(file), NULL);
			++index;
			++index2;
		}
		else
			++index2;
	}
	new_tab[index] = NULL;
	ft_free_strtab(file);
	return (new_tab);
}

int	ft_realloc_all_file_tab(t_cmd_list **temp, int i, int j)
{
	(*temp)->file = ft_realloc_file_tab((*temp)->file, i, j);
	if ((*temp)->file == MALLOC_FAIL)
		return (FAILURE);
	(*temp)->file_mode = ft_realloc_file_mode((*temp)->file_mode, i, j);
	if ((*temp)->file_mode == MALLOC_FAIL)
		return (FAILURE);
	(*temp)->file_type = ft_realloc_file_mode((*temp)->file_type, i, j);
	if ((*temp)->file_type == MALLOC_FAIL)
		return (FAILURE);
	return (SUCCESS);
}
