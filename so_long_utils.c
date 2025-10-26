/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 23:42:53 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/08/11 03:24:17 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

#include <setjmp.h>

#include <errno.h>
#include <string.h>

int	ft_exit(int error, t_map_props *props)
{
	if (error == SMOOTH_EXECUTION)
	{
		free_map(props);
		exit(EXIT_SUCCESS);
	}
	else if (error == INSUFFICIENT_ARGS)
		ft_putendl_fd("Error:\nInsufficient arguments", 2);
	else if (error == INSUFFICIENT_MAP_NAME)
		ft_putendl_fd("Error:\nInsufficient map name", 2);
	else if (error == FAILED_TO_PARSE_MAP)
		ft_putendl_fd("Error:\nFailed to parse map", 2);
	else if (error == INSUFFICIENT_MAP_SHAPE_OR_CHAR)
		ft_putendl_fd("Error:\nInsufficient map shape or character input", 2);
	else if (error == INSUFFICIENT_EDGES_OR_EXIT)
		ft_putendl_fd("Error:\nInsufficient edges or exit", 2);
	else if (error == INSUFFICIENT_COLLECTABLES)
		ft_putendl_fd("Error:\nInsufficient collectables", 2);
	else if (error == INSUFFICIENT_PLAYERS)
		ft_putendl_fd("Error:\nInsufficient players", 2);
	else if (error == INSUFFICIENT_PLAYER_PATH)
		ft_putendl_fd("Error:\nInsufficient player path", 2);
	free_map(props);
	exit(EXIT_FAILURE);
}

void	free_map(t_map_props *props)
{
	free_all(props->map);
	if (props->mlx)
	{
		free_images(props->mlx, &(props->images));
		mlx_terminate(props->mlx);
	}
}

void	free_all(char **strs)
{
	int	i;

	i = 0;
	if (!strs)
		return ;
	while (strs[i])
		free(strs[i++]);
	free(strs);
}

void	ft_null_props(t_map_props *props)
{
	props->mlx = NULL;
	props->map = NULL;
	props->images.floor = NULL;
	props->images.wall = NULL;
	props->images.player = NULL;
	props->images.collect = NULL;
	props->collectables = 0;
	props->keys_enabled = 1;
}

void	ft_check_map_name(char *name, t_map_props *props)
{
	int	end;

	end = ft_strlen(name);
	if (end < 4 || ft_strncmp(name + end - 4, ".ber", 4) != 0)
		ft_exit(INSUFFICIENT_MAP_NAME, props);
}
