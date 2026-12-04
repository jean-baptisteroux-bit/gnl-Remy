/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rphilipo <rphilipo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 20:06:22 by rphilipo          #+#    #+#             */
/*   Updated: 2026/12/04 22:33:30 by rphilipo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

char	*extract_line(char *memkeep)
{
	size_t	i;
	char	*extract;

	i = 0;
	if (!memkeep || !memkeep[i])
		return (NULL);
	while (memkeep[i] && memkeep[i] != '\n')
		i++;
	if (memkeep[i] == '\n')
		i++;
	extract = malloc(sizeof(char) * i + 1);
	if (!extract)
		return (NULL);
	extract[i] = '\0';
	while (i--)
		extract[i] = memkeep[i];
	return (extract);
}

char	*next_line(char *memkeep)
{
	size_t	i;
	size_t	j;
	char	*nl;

	i = 0;
	j = 0;
	while (memkeep && memkeep[i] && memkeep[i] != '\n')
		i++;
	if (!memkeep || !memkeep[i] || memkeep[i] != '\n')
	{
		free(memkeep);
		return (NULL);
	}
	nl = malloc(sizeof(char) * ft_strlen(memkeep) - i + 1);
	if (!nl)
	{
		free(memkeep);
		return (NULL);
	}
	i++;
	while (memkeep[i])
		nl[j++] = memkeep[i++];
	nl[j] = '\0';
	free(memkeep);
	return (nl);
}

char	*read_to_memkeep(int fd, char *memkeep)
{
	ssize_t	res;
	char	*tmp;
	char	*buffer;

	buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	res = 1;
	while (res > 0)
	{
		res = read(fd, buffer, BUFFER_SIZE);
		if (res < 0)
			break ;
		buffer[res] = '\0';
		tmp = memkeep;
		memkeep = ft_strjoin(memkeep, buffer);
		free(tmp);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free(buffer);
	if (res < 0)
	{
		free(memkeep);
		return (NULL);
	}
	return (memkeep);
}

char	*get_next_line(int fd)
{
	static char	*memkeep;
	char	*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!ft_strchr(memkeep, '\n'))
		memkeep = read_to_memkeep(fd, memkeep);
	if (!memkeep)
		return (NULL);
	line = extract_line(memkeep);
	memkeep = next_line(memkeep);
	return (line);
}
