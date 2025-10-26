/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 02:38:37 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/13 20:34:07 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H

# define SO_LONG_H
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include "MLX42/include/MLX42/MLX42.h"
# include "libft/libft.h"
# define WIN_IMG_SIZE 200
# define WIN_SMALL_IMG_WIDTH 160
# define WIN_SMALL_IMG_HEIGHT 96
# define COLLECTABLES 0
# define EXIT 1
# define INSUFFICIENT_ARGS 2
# define INSUFFICIENT_MAP_NAME 3
# define FAILED_TO_PARSE_MAP 4
# define INSUFFICIENT_MAP 5
# define INSUFFICIENT_EDGES_OR_EXIT 6
# define INSUFFICIENT_COLLECTABLES 7
# define INSUFFICIENT_PLAYERS 8
# define INSUFFICIENT_PLAYER_PATH 9
# define INSUFFICIENT_MAP_SHAPE_OR_CHAR 10
# define SMOOTH_EXECUTION 11
# define TILE_SIZE 32
# define P_OFFSET 25

typedef struct s_images
{
	mlx_image_t		*floor;
	mlx_image_t		*wall;
	mlx_image_t		*player;
	mlx_image_t		*collect;
	mlx_image_t		*exit;
	mlx_image_t		*win;
	mlx_image_t		*win_small;
}	t_images;

typedef struct s_pos
{
	int	y;
	int	x;
}	t_pos;

typedef struct s_map_props
{
	mlx_t		*mlx;
	t_images	images;
	t_pos		pos;
	char		**map;
	int			map_height;
	int			map_width;
	int			collectables;
	int			keys_enabled;
}	t_map_props;

// // UTILITY FUNCTIONS

int		ft_exit(int error, t_map_props *props);
void	free_map(t_map_props *props);
void	free_all(char **strs);
void	ft_null_props(t_map_props *props);
void	ft_check_map_name(char *name, t_map_props *props);
void	free_images(mlx_t *mlx, t_images *map_images);
int		count_newlines(int fd);
void	mlx_wrap(t_map_props *props, mlx_image_t *img, int32_t x, int32_t y);

// // MAP FUNCTIONS

char	**store_map(const char *filename);
void	ft_init_props(const char *file_name, t_map_props *props);
void	flood_fill(char **map, int y, int x, int *arr);
void	ft_verify_map(t_map_props *props);
void	ft_load_map(t_map_props *props);
void	ft_choose_tile(char a, t_map_props *props, int y, int x);

// // TEXTURES

void	ft_load_textures(t_map_props *props);

// // MOVEMENT

void	ft_hook(mlx_key_data_t keydata, void *props);

#endif
