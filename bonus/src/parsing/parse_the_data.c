/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_the_data.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 15:12:54 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/18 22:07:44 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "utils.h"

void	load_player_texture(t_game *game)
{
	load_texture(game, &game->fpp.player_stand[0],
		"./textures/XPM_PLAYER/1.xpm");
	load_texture(game, &game->fpp.player_stand[1],
		"./textures/XPM_PLAYER/2.xpm");
	load_texture(game, &game->fpp.player_stand[2],
		"./textures/XPM_PLAYER/3.xpm");
	load_texture(game, &game->fpp.player_stand[3],
		"./textures/XPM_PLAYER/4.xpm");
	load_texture(game, &game->fpp.player_stand[4],
		"./textures/XPM_PLAYER/5.xpm");
	load_texture(game, &game->fpp.player_stand[5],
		"./textures/XPM_PLAYER/6.xpm");
	load_texture(game, &game->fpp.player_stand[6],
		"./textures/XPM_PLAYER/7.xpm");
	load_texture(game, &game->fpp.player_stand[7],
		"./textures/XPM_PLAYER/8.xpm");
	load_texture(game, &game->fpp.player_stand[8],
		"./textures/XPM_PLAYER/9.xpm");
	load_texture(game, &game->fpp.player_stand[9],
		"./textures/XPM_PLAYER/10.xpm");
	load_texture(game, &game->fpp.player_stand[10],
		"./textures/XPM_PLAYER/11.xpm");
}

void	initialize_the_game_data(t_game *game, t_data *data)
{
	load_texture(game, &game->north_texture, data->texture.no_path);
	load_texture(game, &game->south_texture, data->texture.so_path);
	load_texture(game, &game->east_texture, data->texture.ea_path);
	load_texture(game, &game->west_texture, data->texture.we_path);
	load_texture(game, &game->portal_texture, "./textures/doorgold.xpm");
	load_texture(game, &game->sky_texture, "./textures/sky.xpm");
	load_texture(game, &game->hud_texture, "./textures/HUD1.xpm");
	load_texture(game, &game->hpbar_texture, "./textures/hpbar.xpm");
	load_player_texture(game);
	game->c = ft_doubledup(data->texture.c);
	game->f = ft_doubledup(data->texture.f);
}

void	search_for_doors(t_game *game)
{
	char	**map;
	int		x;
	int		y;

	x = 0;
	y = 0;
	map = game->map;
	game->door = NULL;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
				creat_door(&game->door, x, y);
			if (map[y][x] == 'C')
			{
				map[y][x] = 'P';
				creat_door(&game->door, x, y);
			}
			x++;
		}
		y++;
	}
}

void	map_parsing(t_data *cub3d)
{
	check_map_content(cub3d->map.map, cub3d);
	is_closed(&cub3d->map, cub3d);
	check_the_doors(cub3d);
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
	game->prev_mouse_x = -1;
	game->prev_mouse_y = -1;
	game->mouse_sensivity = MOUSE_SENSITIVITY;
	game->ray_step = game->player.fov / SCREEN_WIDTH;
	game->map_width = cub3d_data.map.map_x;
	game->map_height = cub3d_data.map.map_y;
	initialize_the_game_data(game, &cub3d_data);
	ft_free_data(&cub3d_data);
	search_for_doors(game);
}
