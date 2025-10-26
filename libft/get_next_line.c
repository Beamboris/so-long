/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 18:57:31 by bpetrovi          #+#    #+#             */
/*   Updated: 2025/05/18 03:17:34 by bpetrovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*get_remainder(char **line, char *buffer)
{
	int		i;
	int		a;
	char	*temp;
	char	*chunk;

	a = 0;
	i = ft_indexof(buffer, '\n');
	chunk = ft_substr(buffer, 0, i);
	if (!chunk)
		return (free(*line), NULL);
	temp = ft_strjoin(*line, chunk);
	if (!temp)
		return (free(chunk), free(*line), NULL);
	free(chunk);
	free(*line);
	*line = temp;
	while (buffer[++i])
	{
		buffer[a] = buffer[i];
		buffer[i] = '\0';
		a++;
	}
	buffer[a] = '\0';
	return (*line);
}

static int	look_for_newline(char *buffer, char **line, int fd)
{
	ssize_t		bytesread;
	char		*temp;

	bytesread = 1;
	while (!ft_strrchr(buffer, '\n') && bytesread > 0)
	{
		temp = ft_strjoin(*line, buffer);
		if (!temp)
			return (free(*line), -1);
		free(*line);
		*line = temp;
		bytesread = read(fd, buffer, BUFFER_SIZE);
		if (bytesread == 0)
			break ;
		if (bytesread < 0)
			return (buffer[0] = '\0', free(*line), -1);
		buffer[bytesread] = '\0';
	}
	return (0);
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_strdup("");
	if (!line)
		return (NULL);
	if (look_for_newline(buffer, &line, fd) < 0)
		return (NULL);
	if (ft_strrchr(buffer, '\n'))
		return (get_remainder(&line, buffer));
	buffer[0] = '\0';
	if (line[0] == 0)
		return (free(line), NULL);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>

// int	main(void)
// {
// 	int		fd;
// 	char	*line;
// 	int		i;

// 	i = 0;
// 	fd = 6;
// 	// fd = open("test.txt", O_RDONLY);
// 	// if (fd < 0)
// 	// {
// 	// 	perror("open");
// 	// 	return (1);
// 	// }
// 	while (i < 1)
// 	{
// 		line = get_next_line(fd);
// 		printf("%s", line);
// 		free(line);
// 		i++;
// 	}
// 	close(fd);
// 	return (0);
// }
