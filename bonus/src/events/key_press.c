/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_press.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 06:08:45 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/13 18:52:48 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hooks.h"

int	keypress_hook(int keycode, t_game *game)
{
	if (keycode == XK_Escape)
		mlx_loop_end(game->renderer.mlx);
	if (keycode == XK_Right)
		game->player.is_turning_right = true;
	if (keycode == XK_Left)
		game->player.is_turning_left = true;
	if (keycode == XK_w)
		game->player.is_moving_forawrd = true;
	if (keycode == XK_s)
		game->player.is_moving_backward = true;
	if (keycode == XK_a)
		game->player.is_moving_left = true;
	if (keycode == XK_d)
		game->player.is_moving_right = true;
	return (0);
}
