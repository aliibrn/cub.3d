/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_doors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 16:16:51 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 16:16:54 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "hooks.h"
#include "renderer.h"
#include "utils.h"

#define DOOR_SPEED 0.1f

float	calculate_distance(t_vec2f pos1, t_vec2f pos2)
{
	return (sqrtf((pos1.x - pos2.x) * (pos1.x - pos2.x) + (pos1.y - pos2.y)
			* (pos1.y - pos2.y)));
}

void	check_state(t_door *door, char **map)
{
	if (door->state == 1)
	{
		door->offset += DOOR_SPEED;
		if (door->offset >= 1.0f)
		{
			door->offset = 1.0f;
			door->state = 2;
			map[door->y][door->x] = 'C';
		}
	}
	else if (door->state == 3)
	{
		map[door->y][door->x] = 'P';
		door->offset -= DOOR_SPEED;
		if (door->offset <= 0.0f)
		{
			door->offset = 0.0f;
			door->state = 0;
		}
	}
}

void	update_doors(t_game *g)
{
	t_door	*door;
	t_vec2f	door_pos;
	t_vec2f	player;
	float	distance;

	door = g->door;
	player.x = g->player.x;
	player.y = g->player.y;
	while (door)
	{
		door_pos = (t_vec2f){door->x + 0.5f, door->y + 0.5f};
		distance = calculate_distance(player, door_pos);
		if (distance < DOOR_OPEN_DISTANCE && door->state == 0)
			door->state = 1;
		else if (distance >= DOOR_OPEN_DISTANCE && door->state == 2)
			door->state = 3;
		check_state(door, g->map);
		door = door->next;
	}
}
