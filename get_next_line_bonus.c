/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-bour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:22:53 by yel-bour          #+#    #+#             */
/*   Updated: 2026/12/01 07:11:15 by yel-bour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static void	free_stash(char **stash)
{
	free(*stash);
	*stash = NULL;
}

static char	*get_line(char *stash)
{
	char	*line;
	size_t	i;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	ft_memcpy(line, stash, i);
	line[i] = '\0';
	return (line);
}

static char	*update_stash(char *stash)
{
	char	*rest;
	size_t	i;
	size_t	len;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
		return (free_stash(&stash), NULL);
	i++;
	len = ft_strlen(stash + i);
	if (len == 0)
		return (free_stash(&stash), NULL);
	rest = malloc(len + 1);
	if (!rest)
		return (free_stash(&stash), NULL);
	ft_memcpy(rest, stash + i, len);
	rest[len] = '\0';
	free(stash);
	return (rest);
}

static char	*read_to_stash(int fd, char *stash)
{
	char		*buffer;
	ssize_t		bytes_read;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (free_stash(&stash), NULL);
	bytes_read = 1;
	while (!ft_strchr(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buffer), free_stash(&stash), NULL);
		if (bytes_read > 0)
		{
			stash = append_buffer(stash, buffer, bytes_read);
			if (!stash)
				return (free(buffer), NULL);
		}
	}
	free(buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash[fd])
	{
		stash[fd] = malloc(1);
		if (!stash[fd])
			return (NULL);
		stash[fd][0] = '\0';
	}
	stash[fd] = read_to_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = get_line(stash[fd]);
	if (!line)
		return (free_stash(&stash[fd]), NULL);
	stash[fd] = update_stash(stash[fd]);
	return (line);
}
