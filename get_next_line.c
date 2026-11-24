/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaocast <joaocast@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 11:49:14 by joaocast          #+#    #+#             */
/*   Updated: 2026/11/24 16:55:18 by joaocast         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_to_temp(int fd, char *temp)
{
	char	*buf;
	int		bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
	{
		free(temp);
		return (NULL);
	}
	bytes = 1;
	while (bytes > 0 && !ft_strchr(temp, '\n'))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buf);
			free(temp);
			return (NULL);
		}
		buf[bytes] = '\0';
		temp = ft_strjoin(temp, buf);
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
	temp = save_rest(temp);
	return (line);
}
