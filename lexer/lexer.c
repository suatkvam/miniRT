/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/16 00:46:25 by harici            #+#    #+#             */
/*   Updated: 2026/08/16 00:55:08 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int	lexer_open(t_lexer *lex, const char *path)
{
	lex->line_number = 0;
	lex->fd = open(path, O_RDONLY);
	if (lex->fd < 0)
		return (0);
	return (1);
}

/*
** Tokenizes one raw line into out. Returns 1 when the line carried any
** fields, 0 when it was blank. The raw line is freed either way: the
** tokens are copies owned by the collector.
*/
static int	take_line(t_lexer *lex, t_gc_context *gc, t_line *out, char *raw)
{
	lex->line_number++;
	out->tokens = tokenize(gc, raw);
	free(raw);
	if (!out->tokens)
		return (0);
	out->count = count_tokens(out->tokens);
	out->number = lex->line_number;
	return (out->count > 0);
}

/*
** Reads the next non-blank line. Returns 1 when out was filled, 0 at end
** of file, -1 if an allocation failed. Blank lines never reach the parser.
*/
int	lexer_next(t_lexer *lex, t_gc_context *gc, t_line *out)
{
	char	*raw;

	raw = get_next_line(lex->fd);
	while (raw)
	{
		if (take_line(lex, gc, out, raw))
			return (1);
		if (!out->tokens)
			return (-1);
		raw = get_next_line(lex->fd);
	}
	return (0);
}

/*
** get_next_line keeps a static stash per fd. Abandoning a file part-way
** through - which is what happens on the first parse error - would leave
** that stash allocated, so the rest of the file is drained before closing.
*/
void	lexer_close(t_lexer *lex)
{
	char	*raw;

	if (lex->fd < 0)
		return ;
	raw = get_next_line(lex->fd);
	while (raw)
	{
		free(raw);
		raw = get_next_line(lex->fd);
	}
	close(lex->fd);
	lex->fd = -1;
}
