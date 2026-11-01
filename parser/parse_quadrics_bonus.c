/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_quadrics_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 19:55:30 by akivam            #+#    #+#             */
/*   Updated: 2026/11/01 20:15:12 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"
#include "types_bonus.h"
/*
** A strictly positive number: diameters and heights. Zero or negative
** values would divide by zero in the quadric converters.
*/
static int parse_positive_float(const char *token, float *value)
{
	return (parse_float(token, value) && *value > 0);
}

/*
** co <apex x,y,z> <axis> <diameter> <height> <R,G,B>
*/
int parse_cone(t_parser *parser, t_line *line)
{
	t_object	*object;
	t_cone		*cone;

	if(line->count != 6)
		return (parse_fail(parser, "cone (co) takes: x,y,z axis diameter "
				"height R,G,B"));
	object = next_object(parser, OBJ_CONE);
	if(!object)
			return (parse_fail(parser, "too many objects"));
	cone = &object->shape.cone;
	if (!parse_vec3(line->tokens[1], &cone->apex))
		return (parse_fail(parser, "cone apex must be x,y,z"));
	if (!parse_direction(line->tokens[2], &cone->axis))
		return (parse_fail(parser, "cone axis must be a non-zero vector "
				"with components in [-1, 1]"));
	if (!parse_positive_float(line->tokens[3], &cone->diameter))
		return (parse_fail(parser, "cone diameter must be a positive number"));
	if (!parse_positive_float(line->tokens[4], &cone->height))
		return (parse_fail(parser, "cone height must be a positive number"));
	if (!parse_color(line->tokens[5], &cone->color))
		return (parse_fail(parser, "cone color must be R,G,B in [0, 255]"));
	parser->scene->obj_count++;
	return (1);
}
/*
** Diameter, slope and height of a hyperboloid (tokens 3, 4, 5). Split
** out of parse_hyperboloid to stay within the Norm line limit. A slope
** of 0 is allowed: the hyperboloid then degenerates into a cylinder.
*/

static int parse_hyperboloid_sizes(t_parser *parser, t_line *line, t_hyperboloid *hyperboloid)
{
	if(!parse_positive_float(line->tokens[3], &hyperboloid->diameter))
		return (parse_fail(parser, "hyperboloid diameter must be a positive "
				"number"));
	if(parse_float(line->tokens[4], &hyperboloid->slope) || hyperboloid->slope < 0)
			return (parse_fail(parser, "hyperboloid slope must be a number >= 0"));
	if(!parse_positive_float(line->tokens[5], &hyperboloid->height))
			return (parse_fail(parser, "hyperboloid height must be a positive "
				"number"));
	return (1);
}

/*
** hy <center x,y,z> <axis> <diameter> <slope> <height> <R,G,B>
** diameter is the narrowest (throat) width at the center.
*/
int	parse_hyperboloid(t_parser *parser, t_line *line)
{
	t_object		*object;
	t_hyperboloid	*hyperboloid;

	if (line->count != 7)
		return (parse_fail(parser, "hyperboloid (hy) takes: x,y,z axis diameter "
				"slope height R,G,B"));
	object = next_object(parser, OBJ_HYPERBOLOID);
	if (!object)
		return (parse_fail(parser, "too many objects"));
	hyperboloid = &object->shape.hyperboloid;
	if (!parse_vec3(line->tokens[1], &hyperboloid->center))
		return (parse_fail(parser, "hyperboloid center must be x,y,z"));
	if (!parse_direction(line->tokens[2], &hyperboloid->axis))
		return (parse_fail(parser, "hyperboloid axis must be a non-zero vector "
				"with components in [-1, 1]"));
	if (!parse_hyperboloid_sizes(parser, line, hyperboloid))
		return (0);
	if (!parse_color(line->tokens[6], &hyperboloid->color))
		return (parse_fail(parser, "hyperboloid color must be R,G,B in [0, 255]"));
	parser->scene->obj_count++;
	return (1);
}

/*
** pa <vertex x,y,z> <axis> <diameter> <height> <R,G,B>
** diameter is the width at the open end, height above the vertex.
*/
int	parse_paraboloid(t_parser *parser, t_line *line)
{
	t_object		*object;
	t_paraboloid	*paraboloid;

	if (line->count != 6)
		return (parse_fail(parser, "paraboloid (pa) takes: x,y,z axis diameter "
				"height R,G,B"));
	object = next_object(parser, OBJ_PARABOLOID);
	if (!object)
		return (parse_fail(parser, "too many objects"));
	paraboloid = &object->shape.paraboloid;
	if (!parse_vec3(line->tokens[1], &paraboloid->vertex))
		return (parse_fail(parser, "paraboloid vertex must be x,y,z"));
	if (!parse_direction(line->tokens[2], &paraboloid->axis))
		return (parse_fail(parser, "paraboloid axis must be a non-zero vector "
				"with components in [-1, 1]"));
	if (!parse_positive_float(line->tokens[3], &paraboloid->diameter))
		return (parse_fail(parser, "paraboloid diameter must be a positive "
				"number"));
	if (!parse_positive_float(line->tokens[4], &paraboloid->height))
		return (parse_fail(parser, "paraboloid height must be a positive number"));
	if (!parse_color(line->tokens[5], &paraboloid->color))
		return (parse_fail(parser, "paraboloid color must be R,G,B in [0, 255]"));
	parser->scene->obj_count++;
	return (1);
}