/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/09 05:56:04 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/13 23:07:28 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "libft.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct s_text
{
	char			*no_path;
	char			*so_path;
	char			*we_path;
	char			*ea_path;
	char			**f;
	char			**c;
}					t_text;

typedef struct s_list
{
	char			*first;
	char			*second;
	struct s_list	*next;
	struct s_list	*prev;
}					t_list;

typedef struct s_map
{
	char			**map;
	int				map_y;
	int				map_x;
}					t_map;

typedef struct s_data
{
	t_text			texture;
	t_map			map;
	t_list			*list;
	char			**temp_arr;
}					t_data;

// ###################### linked list
t_list				*ft_lstlast(t_list *lst);
void				ft_lstadd_front(t_list **lst, t_list *new);
void				ft_lstadd_back(t_list **lst, t_list *new);
void				creat_nodes(t_list **head, char *first, char *second);
void				free_list(t_list *head);
// ##################### parsing
char				**get_the_file_contents(char *file_name);
void				check_the_file_content(char **arr, t_data *cub3d);
void				initialise_the_textures(t_list *list, t_data *data);
void				recreate_the_map(t_data *cub3d);
void				is_closed(t_map *map, t_data *cub3d);
void				check_map_content(char **map, t_data *cub3d);
void				check_the_doors(t_data *cub3d);
void				map_parsing(t_data *cub3d);
bool				is_surrounded_by_walls(t_map *map, int x, int y);
// ##################### utils
int					is_empty_line(const char *line);
void				ft_exit(t_data *data, char *str, int flag);
void				ft_print(t_data *cub3d);
int					len(const char *s);
void				ft_free_data(t_data *data);
char				*ft_new_map(char *s, int x);
