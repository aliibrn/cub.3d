/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parsing.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:59:08 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/18 22:04:41 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "libft.h"

void	check_map_content(char **map, t_data *cub3d)
{
	int	i;
	int	y;

	y = 0;
	while (map[y])
	{
		i = 0;
		while (map[y][i])
		{
			if (!ft_strchr(" 01PNSEW\t", map[y][i]))
				ft_exit(cub3d, "MAP CONTENT", 1);
			i++;
		}
		y++;
	}
}

int	check_the_surrounded(t_map *map, int x, int y, int *count)
{
	if (map->map[y][x] == '0' || map->map[y][x] == 'P' || map->map[y][x] == 'C')
	{
		if (!is_surrounded_by_walls(map, x, y))
			return (0);
	}
	if (ft_strchr("NEWS", map->map[y][x]))
	{
		if (!is_surrounded_by_walls(map, x, y))
			return (0);
		(*count)++;
	}
	return (1);
}

void	check_the_doors(t_data *cub3d)
{
	char	**map;
	int		y;
	int		x;

	x = 0;
	y = 0;
	map = cub3d->map.map;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'C' || map[y][x] == 'P')
			{
				if ((map[y][x - 1] != '1' && map[y][x + 1] != '1') && (map[y
						- 1][x] != '1' && map[y + 1][x] != '1'))
					ft_exit(cub3d, "a door is not sorrounded by walls", 1);
			}
			x++;
		}
		y++;
	}
}

void	is_closed(t_map *map, t_data *cub3d)
{
	int	x;
	int	y;
	int	count;

	x = 0;
	y = 0;
	count = 0;
	while (map->map[y])
	{
		x = 0;
		while (map->map[y][x])
		{
			if (!check_the_surrounded(map, x, y, &count))
				ft_exit(cub3d, "The map is not serrounded by walls!", 1);
			x++;
		}
		y++;
	}
	if (count > 1 || count == 0)
		ft_exit(cub3d, "player error", 1);
}

void	recreate_the_map(t_data *cub3d)
{
	char	**new_map;
	int		i;

	i = 0;
	new_map = (char **)malloc(sizeof(char *) * (cub3d->map.map_y + 1));
	while (i < cub3d->map.map_y)
	{
		new_map[i] = ft_new_map(cub3d->map.map[i], cub3d->map.map_x);
		i++;
	}
	new_map[i] = NULL;
	ft_freedouble(cub3d->map.map);
	cub3d->map.map = ft_doubledup(new_map);
	ft_freedouble(new_map);
}
