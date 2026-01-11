/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_mini_map.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 16:17:09 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/18 22:04:53 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "renderer.h"
#include "utils.h"
#include "vec2.h"
#include <math.h>
#include <time.h>

static void	render_minimap(t_game *g, float angle, t_vec2f *pmap_pos)
{
	float	dx;
	float	dy;
	float	distance;
	t_vec2f	ray_hit;
	float	length;

	raycasting(angle, g, NULL, &distance);
	ray_hit.x = pmap_pos->x + cos(angle) * distance * MAP_CELL_SIZE;
	ray_hit.y = pmap_pos->y + sin(angle) * distance * MAP_CELL_SIZE;
	dx = ray_hit.x - pmap_pos->x;
	dy = ray_hit.y - pmap_pos->y;
	length = sqrt(dx * dx + dy * dy);
	if (length > RADIUS)
	{
		ray_hit.x = pmap_pos->x + (dx / length) * RADIUS;
		ray_hit.y = pmap_pos->y + (dy / length) * RADIUS;
	}
	draw_line(g, (t_vec2){pmap_pos->x, pmap_pos->y}, (t_vec2){ray_hit.x,
		ray_hit.y}, MAGENTA);
}

void	draw_player(t_game *g)
{
	t_vec2f	pmap_pos;
	float	angle;

	pmap_pos = (t_vec2f){g->mini.pmap_pos.x, g->mini.pmap_pos.y};
	draw_circle(g, pmap_pos.x, pmap_pos.y, 4);
	angle = g->player.angle - g->player.half_fov;
	while (angle < g->player.angle + g->player.half_fov)
	{
		render_minimap(g, angle, &pmap_pos);
		angle += g->ray_step;
	}
}

void	draw_circular_border(t_game *g)
{
	int	x;
	int	y;
	int	screen_x;
	int	screen_y;

	y = -RADIUS;
	while (y <= RADIUS)
	{
		x = -RADIUS;
		while (x <= RADIUS)
		{
			if (x * x + y * y <= RADIUS * RADIUS)
			{
				screen_x = g->mini.map_center_x + x;
				screen_y = g->mini.map_center_y + y;
				plot_pixel(&g->renderer.image, screen_x, screen_y, BLACK);
			}
			x++;
		}
		y++;
	}
}

void	draw_the_map_contents_inside_circular_border(t_game *game)
{
	int	y;
	int	x;

	y = -RADIUS;
	while (y <= RADIUS)
	{
		x = -RADIUS;
		while (x <= RADIUS)
		{
			check_and_draw(game, x, y);
			x++;
		}
		y++;
	}
}

void	draw_map(t_game *game)
{
	game->mini.map_center_x = game->screen_width - 10 - RADIUS - 10;
	game->mini.map_center_y = 120;
	game->mini.player_x = game->player.x * MAP_CELL_SIZE;
	game->mini.player_y = game->player.y * MAP_CELL_SIZE;
	game->mini.pmap_pos.x = game->mini.map_center_x + (game->mini.player_x
			- game->player.x * MAP_CELL_SIZE);
	game->mini.pmap_pos.y = game->mini.map_center_y + (game->mini.player_y
			- game->player.y * MAP_CELL_SIZE);
	draw_circular_border(game);
	draw_the_map_contents_inside_circular_border(game);
	draw_player(game);
}
