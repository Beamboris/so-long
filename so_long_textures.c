/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_textures.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 17:22:52 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/11 03:39:04 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	load_texture(t_map_props *props, mlx_image_t **img_to_load, char *path)
{
	mlx_texture_t	*texture;

	texture = mlx_load_png(path);
	if (!texture)
		ft_exit(EXIT_FAILURE, props);
	*img_to_load = mlx_texture_to_image(props->mlx, texture);
	mlx_delete_texture(texture);
	if (!*img_to_load)
		ft_exit(EXIT_FAILURE, props);
}

void	ft_load_textures(t_map_props *props)
{
	load_texture(props, &(props->images.floor), "assets/floor.png");
	load_texture(props, &(props->images.wall), "assets/wall.png");
	load_texture(props, &(props->images.player), "assets/player.png");
	load_texture(props, &(props->images.collect), "assets/collect.png");
	load_texture(props, &(props->images.exit), "assets/exit.png");
	load_texture(props, &(props->images.win), "assets/win.png");
	load_texture(props, &(props->images.win_small), "assets/win_small.png");
}
