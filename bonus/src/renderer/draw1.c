/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw1.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 16:17:17 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 16:17:19 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	draw_door(t_game *g, int x, float wall_height, t_ray *data)
{
	int		y;
	t_vec2	draw;
	t_vec2f	t_cord;
	float	door_pos_offset;

	door_pos_offset = 0.0f;
	if (g->temp->state == 1 || g->temp->state == 3)
		door_pos_offset = g->temp->offset;
	t_cord.x = fmodf(data->hit.x + data->hit.y + door_pos_offset, 1.0f)
		* g->portal_texture.width;
	draw.x = g->screen_height_2 - wall_height;
	draw.y = (int)(draw.x + 2.0f * wall_height);
	if (draw.y >= g->screen_height)
		draw.y = g->screen_height - 1;
	y = draw.x;
	if (y < 0)
		y = 0;
	while (y < draw.y)
	{
		t_cord.y = get_texture_y_cord(&g->portal_texture, y, draw.x,
				wall_height);
		plot_pixel(&g->renderer.image, x, y,
			get_pixel_color(&g->portal_texture.image, t_cord.x, t_cord.y));
		y++;
	}
}

void	draw_wall_or_door(t_game *g, int x, float wall_height, t_ray *data)
{
	t_door	*temp;

	if (g->ray_object == 'P')
	{
		temp = g->door;
		while (temp)
		{
			if ((int)data->hit.x == temp->x && (int)data->hit.y == temp->y)
			{
				g->temp = temp;
				draw_door(g, x, wall_height, data);
				break ;
			}
			temp = temp->next;
		}
	}
	else
	{
		draw_wall(g, x, wall_height, data);
	}
}
