/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 18:50:57 by akivam            #+#    #+#             */
/*   Updated: 2026/06/05 23:09:48 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	clean_stash(t_gnl *stash, char *buffer)
{
	free(buffer);
	free(stash->buffer);
	stash->buffer = NULL;
	stash->len = 0;
}

int	fill_stash(int fd, t_gnl *stash)
{
	char	*buffer;
	ssize_t	read_bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (0);
	while (!ft_memmem(stash->buffer, stash->len, "\n", 1))
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
			return (clean_stash(stash, buffer), 0);
		if (read_bytes == 0)
			break ;
		if (!stash_append(stash, buffer, read_bytes))
			return (clean_stash(stash, buffer), 0);
	}
	free(buffer);
	return (1);
}

char	*extract_line(t_gnl *stash)
{
	char	*newline_pos;
	char	*line;
	char	*new_buffer;
	size_t	line_len;
	size_t	left_over;

	if (!stash->buffer || stash->len == 0)
		return (NULL);
	newline_pos = ft_memmem(stash->buffer, stash->len, "\n", 1);
	if (newline_pos)
		line_len = newline_pos - stash->buffer + 1;
	else
		line_len = stash->len;
	line = ft_strndup(stash->buffer, line_len);
	left_over = stash->len - line_len;
	if (left_over > 0)
		new_buffer = ft_strndup(stash->buffer + line_len, left_over);
	else
		new_buffer = NULL;
	free(stash->buffer);
	stash->buffer = new_buffer;
	stash->len = left_over;
	return (line);
}

char	*get_next_line(int fd)
{
	static t_gnl	stash[MAX_FD];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (fd >= MAX_FD)
		return (NULL);
	if (!fill_stash(fd, &stash[fd]))
		return (NULL);
	return (extract_line(&stash[fd]));
}
