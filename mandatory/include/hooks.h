/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:32 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 05:58:07 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "cub3d.h"
#include <X11/keysym.h>

#define DOOR_OPEN_RADIUS 0.5
#define DOOR_OPEN_DISTANCE 1.6f

void	turn_right(t_player *player);
void	turn_left(t_player *player);
int		keyrelease_hook(int keycode, t_game *game);
int		keypress_hook(int keycode, t_game *g);
int		mouse_move_hook(int x, int y, t_game *game);
void	move_forward(t_player *player, char **map);
void	move_backward(t_player *player, char **map);
void	move_left(t_player *player, char **map);
void	move_right(t_player *player, char **map);
