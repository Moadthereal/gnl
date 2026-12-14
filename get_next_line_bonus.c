/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majnaou <majnaou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 09:29:17 by majnaou           #+#    #+#             */
/*   Updated: 2026/12/12 09:29:22 by majnaou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

t_list	*find_node(t_list **stash, int fd)
{
	t_list	*new;
	t_list	*corrent;

	corrent = *stash;
	while (corrent)
	{
		if (corrent->fd == fd)
			return (corrent);
		corrent = corrent->next;
	}
	new = malloc(sizeof(t_list));
	if (NULL == new)
		return (NULL);
	new->content = NULL;
	new->fd = fd;
	new->next = *stash;
	*stash = new;
	return (new);
}

int	has_newline(char *stash)
{
	size_t	i;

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

char	*free_node(t_list **stash, t_list *node, char *buffer)
{
	free(buffer);
	while (*stash && *stash != node)
		stash = &(*stash)->next;
	if (*stash)
		*stash = node->next;
	free(node->content);
	free(node);
	return (NULL);
}

char	*read_line(int fd, char *buffer, t_list *stash)
{
	ssize_t	bytes_read;

	while (1)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (NULL);
		else if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		stash->content = ft_strjoin(stash->content, buffer);
		if (stash->content == NULL)
			return (NULL);
		if (has_newline(stash->content))
			break ;
	}
	return ("");
}

char	*get_next_line(int fd)
{
	static t_list	*stash;
	t_list			*node;
	char			*buffer;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = find_node(&stash, fd);
	if (NULL == node)
		return (NULL);
	buffer = malloc(((size_t)BUFFER_SIZE) + 1);
	if (NULL == buffer)
		return (free_node(&stash, node, NULL));
	if (read_line(fd, buffer, node) == NULL)
		return (free_node(&stash, node, buffer));
	line = extract_line(node->content);
	if (!line)
		return (free_node(&stash, node, buffer));
	node->content = extract_reminder(node->content);
	if (!node->content)
		free_node(&stash, node, NULL);
	free(buffer);
	return (line);
}
