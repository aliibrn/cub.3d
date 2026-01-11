/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:57:42 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 14:57:44 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_digit(char *str)
{
	int	i;
	int	num;

	i = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	num = ft_atoi(str);
	if (num > 255)
		return (0);
	return (1);
}

int	check_colors(char **color)
{
	int	i;

	i = 0;
	if (ft_strlen_arr(color) != 3)
		return (0);
	while (color[i])
	{
		if (!check_digit(color[i]) || !ft_atoi_over(color[i]))
			return (0);
		i++;
	}
	return (1);
}

void	check_texture(t_text *texture, t_data *data)
{
	if (texture->c == NULL || texture->f == NULL || texture->no_path == NULL
		|| texture->so_path == NULL || texture->we_path == NULL
		|| texture->ea_path == NULL)
		ft_exit(data, "missing contents or wrong contents", 1);
	if (!check_colors(texture->c) || !check_colors(texture->f))
		ft_exit(data, "missing contents or wrong contents", 1);
}

char	**check_comma(char *str, t_data *data)
{
	int		i;
	char	**split;

	i = 0;
	while (str[i])
	{
		if (str[i] == ',' && str[i + 1] && str[i + 1] && str[i + 1] == ',')
			ft_exit(data, "missing contents or wrong contents", 1);
		if (str[i] == ',' && !str[i + 1])
			ft_exit(data, "missing contents or wrong contents", 1);
		if (str[0] == ',')
			ft_exit(data, "missing contents or wrong contents", 1);
		i++;
	}
	split = ft_split(str, ',');
	return (split);
}

void	initialise_the_textures(t_list *list, t_data *data)
{
	while (list)
	{
		if (!ft_strcmp(list->first, "NO"))
			data->texture.no_path = ft_strdup(list->second);
		else if (!ft_strcmp(list->first, "SO"))
			data->texture.so_path = ft_strdup(list->second);
		else if (!ft_strcmp(list->first, "WE"))
			data->texture.we_path = ft_strdup(list->second);
		else if (!ft_strcmp(list->first, "EA"))
			data->texture.ea_path = ft_strdup(list->second);
		else if (!ft_strcmp(list->first, "C"))
			data->texture.c = check_comma(list->second, data);
		else if (!ft_strcmp(list->first, "F"))
			data->texture.f = check_comma(list->second, data);
		list = list->next;
	}
	check_texture(&data->texture, data);
}
