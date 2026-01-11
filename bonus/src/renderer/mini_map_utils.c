/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_map_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 19:00:39 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/18 23:10:45 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "renderer.h"
#include "utils.h"
#include "vec2.h"

void	check_and_draw(t_game *game, int x, int y)
{
	int	screen_x;
	int	screen_y;

	if (x * x + y * y <= RADIUS * RADIUS)
	{
		game->mini.map_x = (game->mini.player_x + x) / MAP_CELL_SIZE;
		game->mini.map_y = (game->mini.player_y + y) / MAP_CELL_SIZE;
		if (game->mini.map_x >= 0 && game->mini.map_x < game->map_width
			&& game->mini.map_y >= 0 && game->mini.map_y < game->map_height)
		{
			screen_x = game->mini.map_center_x + x;
			screen_y = game->mini.map_center_y + y;
			if ((x * x + y * y) <= RADIUS * RADIUS)
			{
				plot_pixel(&game->renderer.image, screen_x, screen_y,
					get_map_color(game, game->mini.map_x, game->mini.map_y));
			}
		}
	}
}

void	draw_circle(t_game *g, int x_center, int y_center, int radius)
{
	int	x;
	int	y;

	y = y_center - radius;
	while (y <= y_center + radius)
	{
		x = x_center - radius;
		while (x <= x_center + radius)
		{
			if (pow(x - x_center, 2) + pow(y - y_center, 2) <= pow(radius, 2))
				plot_pixel(&g->renderer.image, x, y, ORANGE);
			x++;
		}
		y++;
	}
}

static void	init_draw_line(t_vec2 *d, t_vec2 *s, t_vec2 start, t_vec2 end)
{
	d->x = abs(end.x - start.x);
	d->y = abs(end.y - start.y);
	s->x = 1;
	s->y = 1;
	if (start.x >= end.x)
		s->x = -1;
	if (start.y >= end.y)
		s->y = -1;
}

void	draw_line(t_game *g, t_vec2 start, t_vec2 end, int color)
{
	t_vec2	delta;
	t_vec2	step;
	int		err;
	int		e2;

	init_draw_line(&delta, &step, start, end);
	err = delta.x - delta.y;
	while (1)
	{
		plot_pixel(&g->renderer.image, start.x, start.y, color);
		if (start.x == end.x && start.y == end.y)
			break ;
		e2 = 2 * err;
		if (e2 > -delta.y)
		{
			err -= delta.y;
			start.x += step.x;
		}
		if (e2 < delta.x)
		{
			err += delta.x;
			start.y += step.y;
		}
	}
}
