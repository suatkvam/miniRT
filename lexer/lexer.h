/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 23:35:46 by harici            #+#    #+#             */
/*   Updated: 2026/08/16 00:54:59 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "garbage_collector.h"

/*
** One tokenized line. number is the 1-based line number in the file, kept
** so the parser can name the offending line in its error messages; blank
** lines are consumed by the lexer, so it may jump between two calls.
*/
typedef struct s_line
{
	char	**tokens;
	int		count;
	int		number;
}			t_line;

typedef struct s_lexer
{
	int		fd;
	int		line_number;
}			t_lexer;

/*
** Tokens are allocated through the garbage collector, so nothing here
** frees them: the caller wraps each lexer_next/parse pair in
** gc_scope_push and gc_scope_pop, and the tokens die with the scope.
*/

/*tokenize*/
char		**tokenize(t_gc_context *gc, const char *line);
int			count_tokens(char **tokens);

/*lexer*/
int			lexer_open(t_lexer *lex, const char *path);
int			lexer_next(t_lexer *lex, t_gc_context *gc, t_line *out);
void		lexer_close(t_lexer *lex);

#endif
