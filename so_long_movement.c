/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_movement.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 20:33:55 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/13 20:29:52 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	display_win(t_map_props *props)
{
	int	y_center;
	int	x_center;

	x_center = (props->map_width * TILE_SIZE - WIN_IMG_SIZE) / 2;
	y_center = (props->map_height * TILE_SIZE - WIN_IMG_SIZE) / 2;
	if (props->map_width * TILE_SIZE < 200)
	{
		x_center = (props->map_width * TILE_SIZE - WIN_SMALL_IMG_WIDTH) / 2;
		y_center = (props->map_width * TILE_SIZE - WIN_SMALL_IMG_HEIGHT) / 2;
		mlx_wrap(props, props->images.win_small, x_center, y_center);
	}
	else
		mlx_wrap(props, props->images.win, x_center, y_center);
	props->keys_enabled = 0;
}

void	ft_redraw_upper_tile(t_map_props *props)
{
	int		one_above;
	char	tile;

	one_above = props->pos.y - 1;
	tile = props->map[one_above][props->pos.x];
	ft_choose_tile(tile, props, one_above, props->pos.x);
}

void	move_player(t_map_props *props, t_pos dir)
{
	mlx_wrap(props, props->images.floor,
		props->pos.x * TILE_SIZE, props->pos.y * TILE_SIZE);
	if (props->map[props->pos.y][props->pos.x] == 'e')
		mlx_wrap(props, props->images.exit,
			props->pos.x * TILE_SIZE, props->pos.y * TILE_SIZE);
	ft_redraw_upper_tile(props);
	props->pos.x += dir.x;
	props->pos.y += dir.y;
	mlx_wrap(props, props->images.player,
		props->pos.x * TILE_SIZE, props->pos.y * TILE_SIZE - P_OFFSET);
}

void	ft_handle_movement(t_map_props *props, t_pos dir)
{
	int			x;
	int			y;
	static int	collected;

	y = props->pos.y;
	x = props->pos.x;
	if (props->map[y + dir.y][x + dir.x] == '1')
		return ;
	else if (props->map[y + dir.y][x + dir.x] == 'c')
	{
		(props->map[y + dir.y][x + dir.x] = 'o');
		mlx_wrap(props, props->images.floor,
			(x + dir.x) * TILE_SIZE, (y + dir.y) * TILE_SIZE);
		collected++;
	}
	move_player(props, dir);
	if (props->map[y + dir.y][x + dir.x] == 'e' &&
		collected == props->collectables)
		display_win(props);
}

void	ft_hook(mlx_key_data_t keydata, void *param)
{
	t_map_props	*props;

	props = (t_map_props *)param;
	if (keydata.action == MLX_RELEASE)
	{
		if (props->keys_enabled == 1)
		{
			if (keydata.key == MLX_KEY_UP)
				ft_handle_movement(props, (t_pos){-1, 0});
			else if (keydata.key == MLX_KEY_LEFT)
				ft_handle_movement(props, (t_pos){0, -1});
			else if (keydata.key == MLX_KEY_DOWN)
				ft_handle_movement(props, (t_pos){1, 0});
			else if (keydata.key == MLX_KEY_RIGHT)
				ft_handle_movement(props, (t_pos){0, 1});
		}
		if (keydata.key == MLX_KEY_ESCAPE)
			ft_exit(EXIT_FAILURE, props);
	}
}
