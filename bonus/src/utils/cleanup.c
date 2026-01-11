/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:50 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/18 23:25:18 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"
#include "cub3d.h"
#include <mlx.h>

void	ft_free_matrix(char **mat)
{
	size_t	i;

	i = 0;
	while (mat && mat[i])
		free(mat[i++]);
	free(mat);
}

void	ft_free_doors(t_door *door)
{
	t_door	*temp;

	if (door)
	{
		while (door != NULL)
		{
			temp = door;
			door = door->next;
			if (temp)
				free(temp);
		}
	}
}

void	cleanup(t_game *game)
{
	int	i;

	mlx_destroy_image(game->renderer.mlx, game->renderer.image.img);
	mlx_destroy_image(game->renderer.mlx, game->west_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->south_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->east_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->north_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->portal_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->sky_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->hpbar_texture.image.img);
	mlx_destroy_image(game->renderer.mlx, game->hud_texture.image.img);
	i = 0;
	while (i <= 10)
	{
		mlx_destroy_image(game->renderer.mlx,
			game->fpp.player_stand[i].image.img);
		i++;
	}
	mlx_destroy_window(game->renderer.mlx, game->renderer.win);
	mlx_destroy_display(game->renderer.mlx);
	free(game->renderer.mlx);
	ft_free_matrix(game->map);
	ft_free_matrix(game->c);
	ft_free_matrix(game->f);
	ft_free_doors(game->door);
}
