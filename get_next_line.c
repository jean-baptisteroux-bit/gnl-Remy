/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rphilipo <rphilipo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 20:06:22 by rphilipo          #+#    #+#             */
/*   Updated: 2026/12/01 23:47:06 by rphilipo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>

char	*stash(char *s)
{
	char	*memkeep;
	size_t	i;

	i = 0;
	memkeep = ft_strdup(buffer);
	while (memkeep[i] != '\n')
		i++;
	while (buffer[j] !
	ft_strjoin(memkeep + i, buffer);
}

char	*get_next_line(int fd)
{
	size_t	i;
	char	*memkeep;
	char	*res;

	while (1)
	{
		i = 0;
		read(fd, buffer, BUFFER_SIZE);
		while (buffer[i] != '\n' && i <= BUFFER_SIZE)
			i++;
		if (i == BUFFER_SIZE)
		{
			memkeep = ft_strdup(buffer);
			memkeep = ft_strjoin(buffer);
		}
		else
		{
			memkeep = ft_strjoin(buffer);
			return (ft_newstrdup(memkeep));
		}
	}




	close(fd);
}
