/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 02:43:12 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/13 19:21:42 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "colors.h"
#include "libft.h"
#include "parsing.h"
#include "player.h"
#include "renderer.h"
#include "vec2.h"
#include <X11/X.h>
#include <pthread.h>

#define TWO_PI 6.283185307179586232

#define CUB3D_USAGE "usage ./cub3d [/path/to/map.cub]!"
#define ERR_INVALID_FILENAME "The map file must be ending with .cub!"
#define ERR_NO_PLAYER "No player found!"

typedef struct s_game
{
	t_renderer	renderer;
	t_player	player;
	t_texture	west_texture;
	t_texture	east_texture;
	t_texture	north_texture;
	t_texture	south_texture;
	char		**map;
	int			screen_width;
	int			screen_height;
	int			screen_width_2;
	int			screen_height_2;
	float		mouse_sensivity;
	char		**c;
	char		**f;
	float		ray_step;
}				t_game;

typedef struct s_ray
{
	t_vec2f		dir;
	int			map_x;
	int			map_y;
	t_vec2f		pos;
	t_vec2f		step;
	int			side;
	t_vec2f		delta;
	t_vec2f		side_dist;
	t_vec2f		hit;
}				t_ray;

void			parse_the_data(char *map, t_game *game);
void			setup(t_game *game, int ac, char **av);
void			render(t_game *game);
void			raycasting(float angle, t_game *game, t_ray *ray_ptr,
					float *distance);
