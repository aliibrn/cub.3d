/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 06:10:28 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 06:17:20 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hooks.h"
#include "utils.h"

int	mouse_move_hook(int x, int y, t_game *game)
{
	int		delta_x;
	float	angle_change;

	(void)y;
	if (game->prev_mouse_x != -1 && game->prev_mouse_y != -1)
	{
		delta_x = x - game->screen_width_2;
		angle_change = delta_x * game->mouse_sensivity;
		game->player.angle += angle_change;
		game->player.angle = normalize_angle(game->player.angle);
	}
	mlx_mouse_move(game->renderer.mlx, game->renderer.win,
		game->screen_width_2, game->screen_height_2);
	game->prev_mouse_x = game->screen_width_2;
	game->prev_mouse_y = game->screen_height_2;
	return (0);
}
