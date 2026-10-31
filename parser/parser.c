/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:41:27 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:42:48 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"

/*
** Records why the current line was rejected and returns 0, so element
** parsers can write: return (parse_fail(p, "..."));
*/
int	parse_fail(t_parser *p, const char *message)
{
	p->error = message;
	return (0);
}

/*
** Reads and parses one line inside its own gc scope, so the tokens are
** freed as soon as the line is done and memory stays flat however long
** the file is. Returns 1 to go on, 0 at end of file, -1 after printing
** an error.
*/
static int	parse_next(t_parser *p, t_lexer *lex, t_gc_context *gc)
{
	t_line	line;
	int		status;

	if (!gc_scope_push(gc))
		return (ft_err_printf("Error\nOut of memory\n"), -1);
	status = lexer_next(lex, gc, &line);
	if (status == 1 && !dispatch_line(p, &line))
	{
		ft_err_printf("Error\nLine %d: %s\n", line.number, p->error);
		status = -1;
	}
	else if (status < 0)
		ft_err_printf("Error\nCannot read scene file\n");
	gc_scope_pop(gc);
	return (status);
}

static int	check_required(t_parser *p)
{
	if (!p->has_ambient)
		return (ft_err_printf("Error\nScene has no ambient light (A)\n"), 0);
	if (!p->has_camera)
		return (ft_err_printf("Error\nScene has no camera (C)\n"), 0);
	return (1);
}

/*
** Fills *scene from the .rt file at path. Returns 1 on success; on
** failure prints "Error\n" and the reason on stderr and returns 0, with
** *scene only partly filled. The scene holds no pointers, so there is
** nothing for the caller to free either way.
*/
int	parse_scene_file(const char *path, t_scene *scene)
{
	t_parser		p;
	t_lexer			lex;
	t_gc_context	*gc;
	int				status;

	ft_bzero(scene, sizeof(*scene));
	ft_bzero(&p, sizeof(p));
	p.scene = scene;
	if (!lexer_open(&lex, path))
		return (ft_err_printf("Error\nCannot open scene file: %s\n", path), 0);
	gc = gc_create();
	if (!gc)
		return (lexer_close(&lex), ft_err_printf("Error\nOut of memory\n"), 0);
	status = parse_next(&p, &lex, gc);
	while (status == 1)
		status = parse_next(&p, &lex, gc);
	gc_destroy(gc);
	lexer_close(&lex);
	return (status == 0 && check_required(&p));
}
