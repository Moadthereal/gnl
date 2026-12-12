/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majnaou <majnaou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:35:09 by majnaou           #+#    #+#             */
/*   Updated: 2026/11/25 09:16:43 by majnaou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*free_all(char **stash, char *buffer)
{
	free(buffer);
	free(*stash);
	*stash = NULL;
	return (NULL);
}

int	has_newline(char *stash)
{
	int	i;

	if (NULL == stash)
		return (0);
	i = 0;
	while (stash[i])
	{
		if (stash[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*read_line(int fd, char *buffer, char **stash)
{
	int	bytes_read;

	while (1)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free_all(&(*stash), NULL));
		else if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		*stash = ft_strjoin(*stash, buffer);
		if (*stash == NULL)
			return (free_all(&(*stash), NULL));
		if (has_newline(*stash))
			break ;
	}
	return ("");
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc((size_t)(BUFFER_SIZE) + 1);
	if (NULL == buffer)
		return (NULL);
	if (read_line(fd, buffer, &stash) == NULL)
	{
		free(buffer);
		return (NULL);
	}
	line = extract_line(stash);
	if (line == NULL)
		return (free_all(&stash, buffer));
	stash = extract_reminder(stash);
	free(buffer);
	return (line);
}
