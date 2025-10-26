/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 19:02:00 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/05/17 03:54:55 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_indexof(char *s, char d)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == d)
			return (i);
		i++;
	}
	return (-1);
}
