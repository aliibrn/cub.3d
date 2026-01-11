/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rgb.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:57 by obenchkr          #+#    #+#             */
/*   Updated: 2024/08/16 08:50:45 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

int	ft_rgb(int r, int g, int b)
{
	return (0x0 << 24 | r << 16 | g << 8 | b);
}

int	get_map_color(t_game *game, int x, int y)
{
	if (game->map[y][x] == '1')
		return (BLACK);
	else if (game->map[y][x] == '0')
		return (GRAY);
	else if (game->map[y][x] == 'P')
		return (RED);
	else if (game->map[y][x] == 'C')
		return (GREEN);
	return (BLACK);
}
