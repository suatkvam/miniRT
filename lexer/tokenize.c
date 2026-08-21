/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 23:35:55 by harici            #+#    #+#             */
/*   Updated: 2026/08/16 00:41:08 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

/*
** '\n' counts as a separator so a raw get_next_line result can be fed in
** without trimming the trailing newline first.
*/
static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r');
}

static int	field_count(const char *s)
{
	int	count;

	count = 0;
	while (*s)
	{
		while (*s && is_space(*s))
			s++;
		if (!*s)
			break ;
		count++;
		while (*s && !is_space(*s))
			s++;
	}
	return (count);
}

static int	fill_tokens(t_gc_context *gc, const char *s, char **tokens)
{
	int	i;
	int	len;

	i = 0;
	while (*s)
	{
		while (*s && is_space(*s))
			s++;
		if (!*s)
			break ;
		len = 0;
		while (s[len] && !is_space(s[len]))
			len++;
		tokens[i] = gc_substr(gc, s, 0, len);
		if (!tokens[i])
			return (0);
		i++;
		s += len;
	}
	tokens[i] = NULL;
	return (1);
}

/*
** Splits a line into its whitespace-separated fields. gc_split and ft_split
** both take a single delimiter, but .rt separates fields with spaces or
** tabs, so the split is done here. Returns a NULL-terminated array, or NULL
** if an allocation failed - partial allocations need no cleanup, the
** enclosing gc scope reclaims them. A blank line yields an empty array.
*/
char	**tokenize(t_gc_context *gc, const char *line)
{
	char	**tokens;
	int		total;

	total = field_count(line);
	tokens = gc_malloc(gc, sizeof(char *) * (total + 1));
	if (!tokens)
		return (NULL);
	if (!fill_tokens(gc, line, tokens))
		return (NULL);
	return (tokens);
}

int	count_tokens(char **tokens)
{
	int	count;

	count = 0;
	if (!tokens)
		return (0);
	while (tokens[count])
		count++;
	return (count);
}
