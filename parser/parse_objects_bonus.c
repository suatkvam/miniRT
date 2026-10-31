/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_objects_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:42:22 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:42:22 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

/*
** The bonus build swaps this file in for parse_objects.c. It holds the
** same three parsers for now; bonus-only objects will be added here.
*/

/*
** Hands out the next free slot in the object array, or NULL when it is
** full. obj_count is only bumped once the whole line has parsed, so a
** rejected line leaves no half-filled object behind.
*/
static t_object	*next_object(t_parser *p, t_obj_type type)
{
	t_object	*obj;

	if (p->scene->obj_count >= MAX_OBJECTS)
		return (NULL);
	obj = &p->scene->objects[p->scene->obj_count];
	obj->type = type;
	return (obj);
}

/*
** sp <x,y,z> <diameter> <R,G,B>
*/
int	parse_sphere(t_parser *p, t_line *line)
{
	t_object	*obj;
	t_sphere	*sphere;

	if (line->count != 4)
		return (parse_fail(p, "sphere (sp) takes: x,y,z diameter R,G,B"));
	obj = next_object(p, OBJ_SPHERE);
	if (!obj)
		return (parse_fail(p, "too many objects"));
	sphere = &obj->shape.sphere;
	if (!parse_vec3(line->tokens[1], &sphere->center))
		return (parse_fail(p, "sphere center must be x,y,z"));
	if (!parse_float(line->tokens[2], &sphere->diameter)
		|| sphere->diameter <= 0)
		return (parse_fail(p, "sphere diameter must be a positive number"));
	if (!parse_color(line->tokens[3], &sphere->color))
		return (parse_fail(p, "sphere color must be R,G,B in [0, 255]"));
	p->scene->obj_count++;
	return (1);
}

/*
** pl <x,y,z> <normal> <R,G,B>
*/
int	parse_plane(t_parser *p, t_line *line)
{
	t_object	*obj;
	t_plane		*plane;

	if (line->count != 4)
		return (parse_fail(p, "plane (pl) takes: x,y,z normal R,G,B"));
	obj = next_object(p, OBJ_PLANE);
	if (!obj)
		return (parse_fail(p, "too many objects"));
	plane = &obj->shape.plane;
	if (!parse_vec3(line->tokens[1], &plane->point))
		return (parse_fail(p, "plane point must be x,y,z"));
	if (!parse_direction(line->tokens[2], &plane->normal))
		return (parse_fail(p, "plane normal must be a non-zero vector "
				"with components in [-1, 1]"));
	if (!parse_color(line->tokens[3], &plane->color))
		return (parse_fail(p, "plane color must be R,G,B in [0, 255]"));
	p->scene->obj_count++;
	return (1);
}

/*
** cy <x,y,z> <axis> <diameter> <height> <R,G,B>
*/
int	parse_cylinder(t_parser *p, t_line *line)
{
	t_object	*obj;
	t_cylinder	*cy;

	if (line->count != 6)
		return (parse_fail(p, "cylinder (cy) takes: x,y,z axis diameter "
				"height R,G,B"));
	obj = next_object(p, OBJ_CYLINDER);
	if (!obj)
		return (parse_fail(p, "too many objects"));
	cy = &obj->shape.cylinder;
	if (!parse_vec3(line->tokens[1], &cy->center))
		return (parse_fail(p, "cylinder center must be x,y,z"));
	if (!parse_direction(line->tokens[2], &cy->axis))
		return (parse_fail(p, "cylinder axis must be a non-zero vector "
				"with components in [-1, 1]"));
	if (!parse_float(line->tokens[3], &cy->diameter) || cy->diameter <= 0)
		return (parse_fail(p, "cylinder diameter must be a positive number"));
	if (!parse_float(line->tokens[4], &cy->height) || cy->height <= 0)
		return (parse_fail(p, "cylinder height must be a positive number"));
	if (!parse_color(line->tokens[5], &cy->color))
		return (parse_fail(p, "cylinder color must be R,G,B in [0, 255]"));
	p->scene->obj_count++;
	return (1);
}
