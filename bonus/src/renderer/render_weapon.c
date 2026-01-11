/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_weapon.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 16:17:02 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 16:17:03 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "hooks.h"
#include "renderer.h"
#include "utils.h"
#include <mlx.h>

int	get_texel(t_texture *weapon, int x, int y)
{
	char	*pixel;

	if (x < 0 || x >= weapon->width || y < 0 || y >= weapon->height)
	{
		return (0);
	}
	pixel = weapon->image.addr + (y * weapon->image.size_line + x
			* (weapon->image.bits_per_pixel / 8));
	return (*(int *)pixel);
}

void	weapon_puts(t_game *game, t_texture *player)
{
	int	y;
	int	x;
	int	color;
	int	start_x;
	int	start_y;

	start_x = (game->screen_width - player->width) / 2;
	start_y = (game->screen_height - player->height) + 10;
	y = 0;
	while (y < player->height)
	{
		x = 0;
		while (x < player->width)
		{
			color = get_texel(player, x, y);
			if (color != 0 && color != -16777216)
				plot_pixel(&game->renderer.image, start_x + x, start_y + y,
					color);
			x++;
		}
		y++;
	}
}

void	draw_hud(t_game *game)
{
	int	y;
	int	x;
	int	color;
	int	start_x;
	int	start_y;

	start_x = game->screen_width - game->hud_texture.width - 10;
	start_y = (game->screen_height - game->hud_texture.height) - 60;
	y = 0;
	while (y < game->hud_texture.height)
	{
		x = 0;
		while (x < game->hud_texture.width)
		{
			color = get_texel(&game->hud_texture, x, y);
			if (color != 0 && color != -16777216)
				plot_pixel(&game->renderer.image, start_x + x, start_y + y,
					color);
			x++;
		}
		y++;
	}
}

void	draw_hpbar(t_game *game)
{
	int	y;
	int	x;
	int	color;
	int	start_x;
	int	start_y;

	start_x = 50;
	start_y = (game->screen_height - game->hpbar_texture.height) - 60;
	y = 0;
	while (y < game->hpbar_texture.height)
	{
		x = 0;
		while (x < game->hpbar_texture.width)
		{
			color = get_texel(&game->hpbar_texture, x, y);
			if (color != 0 && color != -16777216)
				plot_pixel(&game->renderer.image, start_x + x, start_y + y,
					color);
			x++;
		}
		y++;
	}
}
