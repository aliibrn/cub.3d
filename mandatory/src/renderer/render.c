/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:19:23 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 19:35:33 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "hooks.h"
#include "renderer.h"
#include "utils.h"
#include <mlx.h>

void	handle_movement(t_game *g)
{
	if (g->player.is_moving_backward)
		move_backward(&g->player, g->map);
	if (g->player.is_moving_forawrd)
		move_forward(&g->player, g->map);
	if (g->player.is_moving_left)
		move_left(&g->player, g->map);
	if (g->player.is_moving_right)
		move_right(&g->player, g->map);
	if (g->player.is_turning_right)
		turn_right(&g->player);
	if (g->player.is_turning_left)
		turn_left(&g->player);
}

void	draw_game(t_game *g)
{
	float	distance;
	int		wall_height;
	int		x;
	float	ray_angle;
	t_ray	data;

	ray_angle = g->player.angle - g->player.half_fov;
	x = 0;
	while (x < g->screen_width)
	{
		raycasting(ray_angle, g, &data, &distance);
		distance *= cos(ray_angle - g->player.angle);
		wall_height = floor(g->screen_height_2 / distance);
		draw_ceiling(g, x, wall_height);
		draw_floor(g, x, wall_height);
		draw_wall(g, x, wall_height, &data);
		ray_angle += g->ray_step;
		x++;
	}
}

static int	render_next_frame(t_game *g)
{
	handle_movement(g);
	draw_game(g);
	mlx_put_image_to_window(g->renderer.mlx, g->renderer.win,
		g->renderer.image.img, 0, 0);
	mlx_do_sync(g->renderer.mlx);
	return (0);
}

void	render(t_game *game)
{
	mlx_loop_hook(game->renderer.mlx, render_next_frame, game);
	mlx_loop(game->renderer.mlx);
	cleanup(game);
}
