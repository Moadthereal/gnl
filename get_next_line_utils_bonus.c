/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: majnaou <majnaou@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 09:29:47 by majnaou           #+#    #+#             */
/*   Updated: 2026/12/12 09:29:59 by majnaou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*extract_line(char *stash)
{
	char	*line;
	size_t		i;
	size_t		newline;
	size_t		k;

	if (NULL == stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		newline = 2;
	else
		newline = 1;
	line = malloc((size_t)i + newline);
	if (NULL == line)
		return (NULL);
	i = 0;
	k = 0;
	while (stash[i] && stash[i] != '\n')
		line[i++] = stash[k++];
	if (newline == 2)
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*extract_reminder(char *stash)
{
	size_t		i;
	size_t		j;
	char	*reminder;

	if (NULL == stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\0' || stash[i + 1] == '\0' )
		return (free_str(stash));
	i++;
	j = 0;
	while (stash[i + j])
		j++;
	reminder = malloc((size_t)j + 1);
	if (NULL == reminder)
		return (free_str(stash));
	j = 0;
	while (stash[i])
		reminder[j++] = stash[i++];
	reminder[j] = '\0';
	free(stash);
	return (reminder);
}

size_t	ft_strlen(char *str)
{
	size_t	i;

	if (NULL == str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*free_str(char *str)
{
	free(str);
	return (NULL);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*join;
	size_t		i;
	size_t		j;

	join = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (NULL == join)
		return (free_str(s1));
	i = 0;
	j = 0;
	while (s1 && s1[i])
		join[j++] = s1[i++];
	i = 0;
	while (s2 && s2[i])
		join[j++] = s2[i++];
	free(s1);
	join[j] = '\0';
	return (join);
}
