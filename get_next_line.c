/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-bour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 15:14:40 by yel-bour          #+#    #+#             */
/*   Updated: 2026/12/01 07:11:04 by yel-bour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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
		bytes_read = read(fd, buffer, (size_t)BUFFER_SIZE);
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
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (free_stash(&stash), NULL);
	if (!stash)
	{
		stash = malloc(1);
		if (!stash)
			return (NULL);
		stash[0] = '\0';
	}
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = get_line(stash);
	if (!line)
		return (free_stash(&stash), NULL);
	stash = update_stash(stash);
	return (line);
}
