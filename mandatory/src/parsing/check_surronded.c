/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_surronded.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 18:32:00 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/18 18:32:02 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "libft.h"

bool	is_surrounded_by_walls(t_map *map, int x, int y)
{
	int	row_len;

	if (y == 0 || y == map->map_y - 1 || x == 0 || x == len(map->map[y]) - 1)
		return (false);
	if (y > 0)
	{
		row_len = len(map->map[y - 1]);
		if (x >= row_len || map->map[y - 1][x] == ' ' || map->map[y
			- 1][x] == '\t')
			return (false);
	}
	if (y < map->map_y - 1)
	{
		row_len = len(map->map[y + 1]);
		if (x >= row_len || map->map[y + 1][x] == ' ' || map->map[y
			+ 1][x] == '\t')
			return (false);
	}
	if (x > 0 && (map->map[y][x - 1] == ' ' || map->map[y][x - 1] == '\t'))
		return (false);
	if (x < len(map->map[y]) - 1 && (map->map[y][x + 1] == ' '
		|| map->map[y][x + 1] == '\t'))
		return (false);
	return (true);
}
