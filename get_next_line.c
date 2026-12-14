/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouhou <abouhou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:27:22 by abouhou           #+#    #+#             */
/*   Updated: 2026/12/14 22:15:53 by abouhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*join(char *stash, char *buff)
{
	char	*tmp;

	tmp = ft_strjoin(stash, buff);
	free(stash);
	return (tmp);
}

static char	*get_line(int fd, char *stash)
{
	char		*buff;
	ssize_t		bytes;

	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!buff)
	{
		free(stash);
		return (NULL);
	}
	bytes = 1;
	while (bytes > 0 && ft_strchr(stash, '\n') < 0)
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(buff);
			free(stash);
			return (NULL);
		}
		buff[bytes] = '\0';
		stash = join(stash, buff);
	}
	free(buff);
	return (stash);
}

static char	*get_next(char *stash)
{
	int	i;

	if (!stash || !stash[0])
		return (NULL);
	i = ft_strchr(stash, '\n');
	if (i < 0)
		return (ft_strdup(stash));
	return (ft_substr(stash, 0, i + 1));
}

static char	*rest(char *stash)
{
	int		i;
	char	*rest;

	i = ft_strchr(stash, '\n');
	if (i < 0 || !stash[i + 1])
	{
		free(stash);
		return (NULL);
	}
	rest = ft_strdup(&stash[i + 1]);
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = get_line(fd, stash);
	line = get_next(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = rest(stash);
	return (line);
}
