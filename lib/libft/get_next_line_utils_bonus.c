/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 18:51:05 by akivam            #+#    #+#             */
/*   Updated: 2026/06/05 23:09:41 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

char	*ft_strndup(const char *str, size_t len)
{
	char	*dup;
	size_t	i;

	i = 0;
	dup = malloc(len + 1);
	if (!dup)
		return (NULL);
	while (i < len)
	{
		dup[i] = str[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

int	stash_append(t_gnl *stash, char *buffer, size_t n)
{
	char	*new_buffer;
	size_t	new_len;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	new_len = stash->len + n;
	new_buffer = malloc(new_len);
	if (!new_buffer)
		return (0);
	while (i < stash->len)
	{
		new_buffer[i] = stash->buffer[i];
		i++;
	}
	while (j < n)
		new_buffer[i++] = buffer[j++];
	free(stash->buffer);
	stash->buffer = new_buffer;
	stash->len = new_len;
	return (1);
}

void	*ft_memmem(void *haystack, size_t haystack_len, void *needle,
		size_t needle_len)
{
	unsigned char	*haystack_ptr;
	unsigned char	*needle_ptr;
	size_t			i;
	size_t			j;

	if (!haystack || !needle || haystack_len == 0 || needle_len == 0)
		return (NULL);
	if (haystack_len < needle_len)
		return (NULL);
	haystack_ptr = (unsigned char *)haystack;
	needle_ptr = (unsigned char *)needle;
	i = 0;
	while (i <= haystack_len - needle_len)
	{
		j = 0;
		while (j < needle_len && haystack_ptr[i + j] == needle_ptr[j])
			j++;
		if (j == needle_len)
			return (haystack_ptr + i);
		i++;
	}
	return (NULL);
}
