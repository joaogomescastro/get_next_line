/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaocast <joaocast@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:49:14 by joaocast          #+#    #+#             */
/*   Updated: 2026/11/28 19:38:30 by joaocast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
	static char	*temp;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	temp = read_to_temp(fd, temp);
	if (!temp)
		return (NULL);
	line = extract_line(temp);
	if (!line)
	{
		free(temp);
		temp = NULL;
		return (NULL);
	}
	temp = save_rest(temp);
	if (!temp && ft_strchr(line, '\n'))
	{
		free(line);
		return (NULL);
	}
	return (line);
}

/*#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}*/