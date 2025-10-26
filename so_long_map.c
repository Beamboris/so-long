/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_map.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 02:55:34 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/11 03:27:45 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	**store_map(const char *filename)
{
	char	**map;
	int		i;
	int		fd;
	int		map_height;

	i = 0;
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	map_height = count_newlines(fd);
	map = (char **)malloc((map_height + 1) * sizeof(char *));
	if (!map)
		return (NULL);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (NULL);
	while (i < map_height)
	{
		map[i] = get_next_line(fd);
		if (!map[i++])
			return (free_all(map), close(fd), NULL);
	}
	map[i] = NULL;
	close(fd);
	return (map);
}

void	flood_fill(char **map, int y, int x, int *arr)
{
	if (map[y][x] == '1' || map[y][x] == 'o' || map[y][x] == 'e' ||
		map[y][x] == 'c')
		return ;
	if (map[y][x] == 'C')
	{
		map[y][x] = 'c';
		arr[COLLECTABLES]++;
	}
	else if (map[y][x] == 'E')
	{
		map[y][x] = 'e';
		arr[EXIT]++;
	}
	else if (map[y][x] == '0')
		map[y][x] = 'o';
	flood_fill(map, y + 1, x, arr);
	flood_fill(map, y - 1, x, arr);
	flood_fill(map, y, x + 1, arr);
	flood_fill(map, y, x - 1, arr);
}

void	ft_choose_tile(char a, t_map_props *props, int y, int x)
{
	mlx_wrap(props, props->images.floor, x * TILE_SIZE, y * TILE_SIZE);
	if (a == '1')
		mlx_wrap(props, props->images.wall, x * TILE_SIZE, y * TILE_SIZE);
	else if (a == 'c')
		mlx_wrap(props, props->images.collect,
			x * TILE_SIZE + 5, y * TILE_SIZE + 10);
	else if (a == 'e')
		mlx_wrap(props, props->images.exit, x * TILE_SIZE, y * TILE_SIZE);
	else if (a == 'P')
		mlx_wrap(props, props->images.player,
			x * TILE_SIZE, y * TILE_SIZE - P_OFFSET);
}

void	ft_load_map(t_map_props *props)
{
	int				x;
	int				y;

	y = 0;
	while (y < props->map_height)
	{
		x = 0;
		while (x < props->map_width)
		{
			ft_choose_tile(props->map[y][x], props, y, x);
			if (props->map[y][x] == 'P')
				props->map[y][x] = 'o';
			x++;
		}
		y++;
	}
}
