/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_vertical_line.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:53 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 06:02:55 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	draw_verical_line(t_game *game, t_vec2f start, t_vec2f end, int color)
{
	if (start.x != end.x || start.y >= game->screen_height)
		return ;
	if (start.y < 0)
		start.y = 0;
	if (end.y >= game->screen_height)
		end.y = game->screen_height - 1;
	while (start.y <= end.y)
	{
		plot_pixel(&game->renderer.image, start.x, start.y, color);
		start.y++;
	}
}
