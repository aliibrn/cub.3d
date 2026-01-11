/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotation.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 06:11:42 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 06:12:16 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "utils.h"

void	turn_right(t_player *player)
{
	player->angle += player->turn_speed;
	player->angle = normalize_angle(player->angle);
}

void	turn_left(t_player *player)
{
	player->angle -= player->turn_speed;
	player->angle = normalize_angle(player->angle);
}
