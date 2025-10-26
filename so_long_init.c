/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 02:09:56 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/13 20:43:04 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ft_init_parametars(t_map_props *props)
{
	int	x;
	int	y;

	y = 0;
	while (props->map[y])
	{
		x = 0;
		while (props->map[y][x])
			x++;
		y++;
	}
	props->map_width = x;
	props->map_height = y;
}

void	ft_init_props(const char *file_name, t_map_props *props)
{
	props->map = store_map(file_name);
	if (!props->map)
		ft_exit(FAILED_TO_PARSE_MAP, props);
	ft_init_parametars(props);
}
