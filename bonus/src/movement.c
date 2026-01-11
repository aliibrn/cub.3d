/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:51:31 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 17:42:35 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hooks.h"
#include "libft.h"
#include "utils.h"
#include "vec2.h"
#include <stdbool.h>

void	move_forward(t_player *p, char **map)
{
	t_vec2f	new_pos;
	t_vec2	c;
	float	player_cos;
	float	player_sin;

	player_cos = cos(p->angle) * p->movement_speed;
	player_sin = sin(p->angle) * p->movement_speed;
	new_pos.x = p->x + player_cos;
	new_pos.y = p->y + player_sin;
	c.x = new_pos.x + player_cos * p->radius;
	c.y = new_pos.y + player_sin * p->radius;
	if (map[c.y][(int)p->x] == '0')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
	if (map[c.y][(int)p->x] == 'C')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
}

void	move_backward(t_player *p, char **map)
{
	t_vec2f	new_pos;
	t_vec2	c;
	float	player_cos;
	float	player_sin;

	player_cos = cos(p->angle) * p->movement_speed;
	player_sin = sin(p->angle) * p->movement_speed;
	new_pos.x = p->x - player_cos;
	new_pos.y = p->y - player_sin;
	c.x = new_pos.x - player_cos * p->radius;
	c.y = new_pos.y - player_sin * p->radius;
	if (map[c.y][(int)p->x] == '0')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
	if (map[c.y][(int)p->x] == 'C')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
}

void	move_left(t_player *p, char **map)
{
	t_vec2f	new_pos;
	t_vec2	c;
	float	player_cos;
	float	player_sin;
	float	angle;

	angle = normalize_angle(p->angle + M_PI_2);
	player_cos = cos(angle) * p->movement_speed;
	player_sin = sin(angle) * p->movement_speed;
	new_pos.x = p->x - player_cos;
	new_pos.y = p->y - player_sin;
	c.x = new_pos.x - player_cos * p->radius;
	c.y = new_pos.y - player_sin * p->radius;
	if (map[c.y][(int)p->x] == '0')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
	if (map[c.y][(int)p->x] == 'C')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
}

void	move_right(t_player *p, char **map)
{
	t_vec2f	new_pos;
	t_vec2	c;
	float	player_cos;
	float	player_sin;
	float	angle;

	angle = normalize_angle(p->angle - M_PI_2);
	player_cos = cos(angle) * p->movement_speed;
	player_sin = sin(angle) * p->movement_speed;
	new_pos.x = p->x - player_cos;
	new_pos.y = p->y - player_sin;
	c.x = new_pos.x - player_cos * p->radius;
	c.y = new_pos.y - player_sin * p->radius;
	if (map[c.y][(int)p->x] == '0')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
	if (map[c.y][(int)p->x] == 'C')
		p->y = new_pos.y;
	if (ft_memchr("C0", map[(int)p->y][c.x], 2))
		p->x = new_pos.x;
}
