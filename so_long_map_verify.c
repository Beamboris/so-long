/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_map_verify.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 15:59:07 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/13 20:45:36 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_player_path(t_map_props *props)
{
	int		arr[2];

	arr[COLLECTABLES] = 0;
	arr[EXIT] = 0;
	flood_fill(props->map, props->pos.y, props->pos.x, arr);
	if (props->collectables != arr[COLLECTABLES] || arr[EXIT] != 1)
		return (1);
	return (0);
}

int	check_player(char **map, t_map_props *props)
{
	int	player;
	int	y;
	int	x;

	y = 0;
	player = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'P')
			{
				props->pos.x = x;
				props->pos.y = y;
				if (player++)
					return (1);
			}
			x++;
		}
		y++;
	}
	if (!player)
		return (1);
	return (0);
}

int	check_edges_and_exit(char **map, t_map_props *props)
{
	int	y;
	int	x;
	int	e;

	e = 0;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'C')
				props->collectables++;
			else if (map[y][x] != '1' && (y == 0 || !map[y + 1]))
				return (1);
			else if (map[y][x] != '1' && (x == 0 || !map[y][x + 1]))
				return (1);
			else if (map[y][x] == 'E')
				if (e++)
					return (1);
			x++;
		}
		y++;
	}
	return (0);
}

int	check_rectangular_and_char(char **map)
{
	size_t	length;
	size_t	x;
	size_t	y;

	y = 0;
	length = ft_strlen(map[0]);
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] != '1' && map[y][x] != '0' && map[y][x] != 'E' &&
				map[y][x] != 'P' && map[y][x] != 'C')
				return (1);
			x++;
		}
		if (x != length || y >= x)
			return (1);
		y++;
	}
	return (0);
}

void	ft_verify_map(t_map_props *props)
{
	if (check_rectangular_and_char(props->map))
		ft_exit(INSUFFICIENT_MAP_SHAPE_OR_CHAR, props);
	else if (check_edges_and_exit(props->map, props))
		ft_exit(INSUFFICIENT_EDGES_OR_EXIT, props);
	else if (props->collectables <= 0)
		ft_exit(INSUFFICIENT_COLLECTABLES, props);
	else if (check_player(props->map, props))
		ft_exit(INSUFFICIENT_PLAYERS, props);
	else if (check_player_path(props))
		ft_exit(INSUFFICIENT_PLAYER_PATH, props);
}
