/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_release.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 06:09:51 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 06:10:52 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hooks.h"

int	keyrelease_hook(int keycode, t_game *game)
{
	if (keycode == XK_Right)
		game->player.is_turning_right = false;
	if (keycode == XK_Left)
		game->player.is_turning_left = false;
	if (keycode == XK_w)
		game->player.is_moving_forawrd = false;
	if (keycode == XK_s)
		game->player.is_moving_backward = false;
	if (keycode == XK_a)
		game->player.is_moving_left = false;
	if (keycode == XK_d)
		game->player.is_moving_right = false;
	return (1);
}
