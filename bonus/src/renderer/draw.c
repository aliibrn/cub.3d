/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 23:02:07 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/18 22:05:08 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static t_texture	*get_texture(t_game *g, t_ray *data)
{
	if (data->side == 0)
	{
		if (data->dir.x > 0)
			return (&g->west_texture);
		else
			return (&g->east_texture);
	}
	else
	{
		if (data->dir.y > 0)
			return (&g->north_texture);
		else
			return (&g->south_texture);
	}
}

void	draw_ceiling(t_game *game, int x, float wall_height)
{
	int			y;
	int			end;
	int			half_height;
	t_texture	*ceiling_texture;
	t_vec2f		t_cord;

	(void)wall_height;
	half_height = game->screen_height / 2;
	end = half_height;
	ceiling_texture = &game->sky_texture;
	t_cord.x = (float)x / game->screen_width * ceiling_texture->width;
	y = 0;
	while (y < end)
	{
		t_cord.y = (float)y / end * ceiling_texture->height;
		plot_pixel(&game->renderer.image, x, y,
			get_pixel_color(&ceiling_texture->image, t_cord.x, t_cord.y));
		y++;
	}
}

int	get_texture_y_cord(t_texture *t, int y, int start, float wall_height)
{
	float	normalized_y;

	normalized_y = (y - start) / (2.0f * wall_height);
	return (fmodf((normalized_y * t->height), t->height));
}

void	draw_wall(t_game *g, int x, float wall_height, t_ray *data)
{
	int			y;
	int			start;
	int			end;
	t_texture	*t;
	t_vec2f		t_cord;

	t = get_texture(g, data);
	if (data->side)
		t_cord.x = fmodf(data->hit.x, 1.0f) * t->width;
	else
		t_cord.x = fmodf(data->hit.y, 1.0f) * t->width;
	start = g->screen_height_2 - wall_height;
	end = (int)(start + 2.0f * wall_height);
	if (end >= g->screen_height)
		end = g->screen_height - 1;
	y = start;
	if (y < 0)
		y = 0;
	while (y < end)
	{
		t_cord.y = get_texture_y_cord(t, y, start, wall_height);
		plot_pixel(&g->renderer.image, x, y, get_pixel_color(&t->image,
				t_cord.x, t_cord.y));
		y++;
	}
}

void	draw_floor(t_game *game, int x, float wall_height)
{
	int	start;
	int	end;
	int	half_height;

	half_height = game->screen_height / 2;
	start = half_height + wall_height;
	end = game->screen_height - 1;
	draw_verical_line(game, (t_vec2f){x, start}, (t_vec2f){x, end},
		ft_rgb(ft_atoi(game->f[0]), ft_atoi(game->f[1]), ft_atoi(game->f[2])));
}
