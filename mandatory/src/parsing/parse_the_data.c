/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_the_data.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 15:12:54 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 19:58:16 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "utils.h"

void	initialize_the_game_data(t_game *game, t_data *data)
{
	load_texture(game, &game->north_texture, data->texture.no_path);
	load_texture(game, &game->south_texture, data->texture.so_path);
	load_texture(game, &game->east_texture, data->texture.ea_path);
	load_texture(game, &game->west_texture, data->texture.we_path);
	game->c = ft_doubledup(data->texture.c);
	game->f = ft_doubledup(data->texture.f);
}

void	map_parsing(t_data *cub3d)
{
	check_map_content(cub3d->map.map, cub3d);
	is_closed(&cub3d->map, cub3d);
	recreate_the_map(cub3d);
}

void	parse_the_data(char *file_name, t_game *game)
{
	char	**data;
	t_data	cub3d_data;

	ft_bzero(&cub3d_data, sizeof(t_data));
	data = get_the_file_contents(file_name);
	check_the_file_content(data, &cub3d_data);
	map_parsing(&cub3d_data);
	game->map = ft_doubledup(cub3d_data.map.map);
	game->renderer = init_renderer();
	game->player = init_player(game->map);
	game->screen_width = SCREEN_WIDTH;
	game->screen_height = SCREEN_HEIGHT;
	game->screen_width_2 = SCREEN_WIDTH / 2;
	game->screen_height_2 = SCREEN_HEIGHT / 2;
	game->ray_step = game->player.fov / SCREEN_WIDTH;
	initialize_the_game_data(game, &cub3d_data);
	ft_free_data(&cub3d_data);
}
