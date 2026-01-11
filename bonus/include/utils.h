/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:42 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/13 19:06:48 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "cub3d.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void	ft_panic(const char *msg);
int		ft_error(const char *msg);
int		ft_rgb(int r, int g, int b);
int		get_map_color(t_game *game, int x, int y);
float	deg_to_rad(float deg);
float	normalize_angle(float angle);
void	cleanup(t_game *g);
void	ft_free_matrix(char **mat);
void	plot_pixel(t_image *img, int x, int y, int color);
int		get_pixel_color(t_image *img, int x, int y);
void	draw_verical_line(t_game *game, t_vec2f start, t_vec2f end, int color);
void	load_texture(t_game *g, t_texture *t, char *file_name);
void	draw_ceiling(t_game *game, int x, float wall_height);
void	draw_wall(t_game *g, int x, float wall_height, t_ray *data);
void	draw_floor(t_game *game, int x, float wall_height);
void	draw_wall_or_door(t_game *g, int x, float wall_height, t_ray *data);
void	draw_hud(t_game *game);
void	draw_hpbar(t_game *game);
int		get_texture_y_cord(t_texture *t, int y, int start, float wall_height);
void	check_and_draw(t_game *game, int x, int y);
void	draw_rect(t_game *g, t_vec2 start, t_vec2 dimensions, int color);
void	draw_circle(t_game *g, int x_center, int y_center, int radius);
void	draw_line(t_game *g, t_vec2 start, t_vec2 end, int color);
int		get_texel(t_texture *weapon, int x, int y);
