/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaocast <joaocast@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:33:10 by joaocast          #+#    #+#             */
/*   Updated: 2026/11/28 19:40:20 by joaocast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*read_to_temp(int fd, char *temp)
{
	char	*buf;
	int		bytes;

	if (ft_strchr(temp, '\n'))
		return (temp);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(temp), NULL);
	buf[0] = '\0';
	bytes = 1;
	while (bytes > 0 && !ft_strchr(buf, '\n'))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes == -1)
			return (free(buf), free(temp), NULL);
		buf[bytes] = '\0';
		temp = ft_strjoin(temp, buf);
		if (!temp)
			bytes = -1;
	}
	free(buf);
	return (temp);
}

char	*extract_line(char *temp)
{
	char	*line;
	size_t	i;

	if (!temp || !temp[0])
		return (NULL);
	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (temp[i] == '\n')
		i++;
	line = malloc (sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	line[i] = '\0';
	while (i--)
		line[i] = temp[i];
	return (line);
}

char	*save_rest(char *temp)
{
	char	*rest;
	size_t	i;
	size_t	j;

	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (temp[i] == '\0')
	{
		free(temp);
		return (NULL);
	}
	rest = malloc(sizeof(char) * (ft_strlen(temp) - i));
	if (!rest)
	{
		free(temp);
		return (NULL);
	}
	i++;
	j = 0;
	while (temp[i])
		rest[j++] = temp[i++];
	rest[j] = '\0';
	free(temp);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*temp[OPEN_MAX];
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	temp[fd] = read_to_temp(fd, temp[fd]);
	if (!temp[fd])
		return (NULL);
	line = extract_line(temp[fd]);
	if (!line)
	{
		free(temp[fd]);
		temp[fd] = NULL;
		return (NULL);
	}
	temp[fd] = save_rest(temp[fd]);
	if (!temp[fd] && ft_strchr(line, '\n'))
	{
		free(line);
		return (NULL);
	}
	return (line);
}
/*#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int	main(void)
{
	int		fd[2];
	char	*line;
	int		i;

	fd[0] = open("a.txt", O_RDONLY);
	fd[1] = open("b.txt", O_RDONLY);
	if (fd[0] < 0 || fd[1] < 0)
		return (1);
	i = 0;
	while (i < 6)
	{
		line = get_next_line(fd[i % 2]);
		if (line)
			printf("fd %d: %s", fd[i % 2], line);
		free(line);
		i++;
	}
	close(fd[0]);
	close(fd[1]);
	return (0);
}*/