/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_the_file.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:58:58 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/18 22:04:33 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "utils.h"

void	get_the_map(char **arr, int y, t_data *cub3d)
{
	int	i;
	int	itter;
	int	l;

	i = 0;
	itter = y;
	while (arr[itter])
	{
		i++;
		itter++;
	}
	cub3d->map.map = (char **)malloc(sizeof(char *) * (i + 1));
	cub3d->map.map_y = i;
	l = 0;
	i = 0;
	while (arr[y])
	{
		cub3d->map.map[i] = ft_strtrim(arr[y], "\n");
		if (len(arr[y]) > l)
			l = len(arr[y]);
		y++;
		i++;
	}
	cub3d->map.map[i] = NULL;
	cub3d->map.map_x = l;
}

void	get_the_data(char *str, t_data *cub3d, t_list **list, int *i)
{
	char	**split;

	split = ft_split_max(str);
	if (split)
	{
		if (ft_strlen_arr(split) == 2)
			creat_nodes(list, split[0], split[1]);
		else
		{
			ft_freedouble(split);
			ft_exit(cub3d, "wrong contents", 1);
		}
		(*i)++;
	}
	ft_freedouble(split);
}

void	check_the_file_content(char **arr, t_data *cub3d)
{
	int		i;
	int		y;

	y = 0;
	i = 0;
	cub3d->temp_arr = arr;
	while (arr[y])
	{
		if (i == 6)
			break ;
		get_the_data(arr[y], cub3d, &cub3d->list, &i);
		y++;
	}
	initialise_the_textures(cub3d->list, cub3d);
	if (arr[y])
	{
		while (is_empty_line(arr[y]))
			y++;
		if (!arr[y])
			ft_exit(cub3d, "NO MAP", 1);
	}
	get_the_map(arr, y, cub3d);
}

size_t	get_file_lines(const char *file_name)
{
	int		fd;
	char	*line;
	size_t	rows;

	fd = open(file_name, O_RDONLY);
	if (fd < 0)
		ft_panic(file_name);
	rows = 0;
	while (true)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		rows++;
		free(line);
	}
	close(fd);
	return (rows);
}

char	**get_the_file_contents(char *file_name)
{
	int		fd;
	char	**map;
	size_t	rows;
	size_t	i;

	fd = open(file_name, O_RDONLY);
	if (fd < 0)
		ft_panic(file_name);
	rows = get_file_lines(file_name);
	map = ft_calloc(rows + 1, sizeof(char *));
	if (!map)
		ft_panic("malloc");
	i = 0;
	while (i < rows + 1)
		map[i++] = get_next_line(fd);
	close(fd);
	return (map);
}
