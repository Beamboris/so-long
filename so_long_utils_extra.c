/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_utils_extra.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 00:30:06 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/13 20:32:44 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_images(mlx_t *mlx, t_images *map_images)
{
	mlx_delete_image(mlx, map_images->floor);
	mlx_delete_image(mlx, map_images->wall);
	mlx_delete_image(mlx, map_images->player);
	mlx_delete_image(mlx, map_images->collect);
	mlx_delete_image(mlx, map_images->exit);
	mlx_delete_image(mlx, map_images->win);
	mlx_delete_image(mlx, map_images->win_small);
}

int	count_newlines(int fd)
{
	int			i;
	int			c;
	char		buffer[1024 + 1];
	ssize_t		bytesread;

	bytesread = 1;
	i = 0;
	c = 0;
	while (bytesread > 0)
	{
		i = 0;
		bytesread = read(fd, buffer, 1024);
		if (bytesread < 0)
			break ;
		buffer[bytesread] = '\0';
		while (buffer[i])
			if (buffer[i++] == '\n')
				c++;
	}
	c++;
	close(fd);
	return (c);
}

void	mlx_wrap(t_map_props *props, mlx_image_t *img, int32_t x, int32_t y)
{
	if (mlx_image_to_window(props->mlx, img, x, y) == -1)
		ft_exit(EXIT_FAILURE, props);
}
