/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:42:22 by harici            #+#    #+#             */
/*   Updated: 2026/11/06 18:52:36 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"
#include "libft.h"

/*
** Bonus table: same elements as the mandatory one, but L goes straight to
** parse_light, so a scene may hold up to MAX_LIGHTS colored lights.
** Returns NULL for an unknown identifier.
*/
static t_parse_fn	find_parser(const char *id)
{
	static const t_element	table[] = {
	{"A", parse_ambient}, {"C", parse_camera}, {"L", parse_light},
	{"sp", parse_sphere}, {"pl", parse_plane}, {"cy", parse_cylinder},
	{"co", parse_cone}, {"hy", parse_hyperboloid},
	{"pa", parse_paraboloid}, {NULL, NULL}};
	int						i;

	i = 0;
	while (table[i].id)
	{
		if (ft_strncmp(id, table[i].id, ft_strlen(table[i].id) + 1) == 0)
			return (table[i].parse);
		i++;
	}
	return (NULL);
}

static int	read_checker(t_parser *p, const char *value, t_object *ex)
{
	if (ex->checker)
		return (parse_fail(p, "checker: given more than once"));
	if (!parse_color(value, &ex->checker_color))
		return (parse_fail(p, "checker must be checker:R,G,B in [0, 255]"));
	ex->checker = 1;
	return (1);
}

/*
** bump:0 is valid and means a smooth surface, the same as leaving it out.
** ex->bump starts at -1 to mark "not given", so a second bump: is caught
** even when the first one was 0.
*/
static int	read_bump(t_parser *p, const char *value, t_object *ex)
{
	if (ex->bump >= 0)
		return (parse_fail(p, "bump: given more than once"));
	if (!parse_float(value, &ex->bump) || ex->bump < 0 || ex->bump > 1)
		return (parse_fail(p, "bump must be bump:<number in [0, 1]>"));
	return (1);
}

/*
** Pops checker: and bump: tokens off the end of the line, in any order,
** and lowers line->count for each, so the object parsers see their usual
** field count and need no changes. The identifier is never popped. The
** values are collected in ex, a scratch t_object, since it already has
** the checker, checker_color and bump fields.
*/
static int	strip_extras(t_parser *p, t_line *line, t_object *ex)
{
	const char	*token;

	while (line->count > 1)
	{
		token = line->tokens[line->count - 1];
		if (ft_strncmp(token, "checker:", 8) == 0)
		{
			if (!read_checker(p, token + 8, ex))
				return (0);
		}
		else if (ft_strncmp(token, "bump:", 5) == 0)
		{
			if (!read_bump(p, token + 5, ex))
				return (0);
		}
		else
			break ;
		line->count--;
	}
	return (1);
}

/*
** The extras belong to the object the line just added. A, C and L add
** none, so an unchanged obj_count means they were put on the wrong line;
** without this check they would land on the previous object.
*/
int	dispatch_line(t_parser *p, t_line *line)
{
	t_object	ex;
	t_parse_fn	parse;
	t_object	*obj;
	int			before;

	ft_bzero(&ex, sizeof(ex));
	ex.bump = -1;
	if (!strip_extras(p, line, &ex))
		return (0);
	parse = find_parser(line->tokens[0]);
	if (!parse)
		return (parse_fail(p, "unknown element type"));
	before = p->scene->obj_count;
	if (!parse(p, line))
		return (0);
	if (!ex.checker && ex.bump < 0)
		return (1);
	if (p->scene->obj_count == before)
		return (parse_fail(p, "checker: and bump: only apply to objects"));
	obj = &p->scene->objects[p->scene->obj_count - 1];
	obj->checker = ex.checker;
	obj->checker_color = ex.checker_color;
	if (ex.bump >= 0)
		obj->bump = ex.bump;
	return (1);
}
