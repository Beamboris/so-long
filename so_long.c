/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 23:35:17 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/11 02:17:54 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <unistd.h>
#include <setjmp.h>
#include <errno.h>

void	ft_init_mlx(t_map_props *props)
{
	props->mlx = mlx_init(props->map_width * TILE_SIZE,
			props->map_height * TILE_SIZE, "So_long", false);
	if (!props->mlx)
		ft_exit(EXIT_FAILURE, props);
}

int	main(int cargs, char **argv)
{
	t_map_props	props;

	ft_null_props(&props);
	if (cargs != 2)
		return (ft_exit(INSUFFICIENT_ARGS, &props));
	ft_check_map_name(argv[1], &props);
	ft_init_props(argv[1], &props);
	ft_verify_map(&props);
	ft_init_mlx(&props);
	ft_load_textures(&props);
	ft_load_map(&props);
	mlx_key_hook(props.mlx, &ft_hook, &props);
	mlx_loop(props.mlx);
	ft_exit(SMOOTH_EXECUTION, &props);
}
