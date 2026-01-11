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
#define SIZE_TEXTURE 11
#define INTERACTION_RANGE 1.5
#define MOUSE_SENSITIVITY 0.0009

#define CUB3D_USAGE "usage ./cub3d [/path/to/map.cub]!"
#define ERR_INVALID_FILENAME "The map file must be ending with .cub!"
#define ERR_NO_PLAYER "No player found!"

#define BLACK 0x000000
#define RED 0xFF0000
#define WHITE 0xFFFFFF
#define ORANGE 0xFFA500
#define MAGENTA 0xFF00FF
#define YELLOW 0x00FF00
#define NAVY 0x000080
#define GREEN 0x00FF00
#define GRAY 0xA9A9A9

typedef struct s_mini
{
	int				map_center_x;
	int				map_center_y;
	int				player_x;
	int				player_y;
	int				map_x;
	int				map_y;
	t_vec2			pmap_pos;
	t_vec2f			ray_hit;
	float			ray_length;
}					t_mini;

typedef struct s_texture_player
{
	t_texture		player_stand[SIZE_TEXTURE];
}					t_text_player;

typedef struct s_game
{
	t_renderer		renderer;
	t_player		player;
	t_texture		west_texture;
	t_texture		east_texture;
	t_texture		north_texture;
	t_texture		south_texture;
	t_texture		portal_texture;
	t_texture		sky_texture;
	t_texture		hud_texture;
	t_texture		hpbar_texture;
	t_text_player	fpp;
	t_mini			mini;
	t_door			*door;
	t_door			*temp;
	char			**map;
	int				screen_width;
	int				screen_height;
	int				screen_width_2;
	int				screen_height_2;
	int				prev_mouse_x;
	int				prev_mouse_y;
	float			mouse_sensivity;
	char			**c;
	char			**f;
	float			ray_step;
	int				map_width;
	int				map_height;
	char			ray_object;
}					t_game;

typedef struct s_ray
{
	t_vec2f			dir;
	int				map_x;
	int				map_y;
	t_vec2f			pos;
	t_vec2f			step;
	int				side;
	t_vec2f			delta;
	t_vec2f			side_dist;
	t_vec2f			hit;
}					t_ray;

void				parse_the_data(char *map, t_game *game);
void				setup(t_game *game, int ac, char **av);
void				render(t_game *game);
void				raycasting(float angle, t_game *game, t_ray *ray_ptr,
						float *distance);
void				draw_map(t_game *cub3d);
void				weapon_puts(t_game *game, t_texture *player);
void				update_doors(t_game *g);
