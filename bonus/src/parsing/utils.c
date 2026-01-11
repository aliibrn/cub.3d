/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 15:01:13 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 23:06:56 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_empty_line(const char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

void	free_list(t_list *tab)
{
	t_list	*temp;

	if (tab)
	{
		while (tab != NULL)
		{
			temp = tab;
			tab = tab->next;
			if (temp->first)
				free(temp->first);
			if (temp->second)
				free(temp->second);
			if (temp)
				free(temp);
		}
	}
}

void	ft_free_data(t_data *data)
{
	if (data->texture.ea_path)
		free(data->texture.ea_path);
	if (data->texture.no_path)
		free(data->texture.no_path);
	if (data->texture.we_path)
		free(data->texture.we_path);
	if (data->texture.so_path)
		free(data->texture.so_path);
	if (data->texture.c)
		ft_freedouble(data->texture.c);
	if (data->texture.f)
		ft_freedouble(data->texture.f);
	ft_freedouble(data->map.map);
	ft_freedouble(data->temp_arr);
	free_list(data->list);
}

void	ft_exit(t_data *data, char *str, int flag)
{
	int	std;
	int	kind;

	std = 1;
	kind = 0;
	if (flag == 1)
	{
		std = 2;
		kind = 1;
		ft_putendl_fd("error", std);
	}
	ft_putendl_fd(str, std);
	if (data)
		ft_free_data(data);
	exit(kind);
}

char	*ft_new_map(char *s, int x)
{
	char	*dub;
	int		i;

	if (!s)
		return (NULL);
	i = 0;
	dub = malloc(sizeof(char) * (x + 1));
	while (s[i])
	{
		if (s[i] == ' ' || s[i] == '\t')
			s[i] = '1';
		dub[i] = s[i];
		i++;
	}
	if (i < x)
	{
		while (i < x)
		{
			dub[i] = '1';
			i++;
		}
	}
	dub[i] = '\0';
	return (dub);
}
