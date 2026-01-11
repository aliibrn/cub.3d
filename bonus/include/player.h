/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:35 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 00:44:53 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "vec2.h"
#include <stdbool.h>

typedef struct s_player
{
	float	x;
	float	y;
	float	angle;
	float	fov;
	float	half_fov;
	float	radius;
	float	turn_speed;
	float	movement_speed;
	bool	is_moving_forawrd;
	bool	is_moving_backward;
	bool	is_moving_right;
	bool	is_moving_left;
	bool	is_turning_right;
	bool	is_turning_left;
}			t_player;

t_player	init_player(char **map);
