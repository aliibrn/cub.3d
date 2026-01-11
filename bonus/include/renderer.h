/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderer.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:38 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/13 19:18:20 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <mlx.h>
#include <stdbool.h>
#include <stdlib.h>

#define WINDOW_TITLE "Cub3D"
#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1000

#define MAP_CELL_SIZE 15
#define RADIUS 90

typedef struct s_door
{
	int				x;
	int				y;
	float			offset;
	int				state;
	struct s_door	*next;
	struct s_door	*prev;
}					t_door;

typedef struct s_image
{
	void			*img;
	void			*addr;
	int				bits_per_pixel;
	int				size_line;
	int				endian;
}					t_image;

typedef struct s_texture
{
	t_image			image;
	int				width;
	int				height;
}					t_texture;

typedef struct s_renderer
{
	void			*mlx;
	void			*win;
	t_image			image;
}					t_renderer;

t_renderer			init_renderer(void);
void				creat_door(t_door **head, int x, int y);
