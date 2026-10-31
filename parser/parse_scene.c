/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:41:27 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:41:27 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

/*
** A <ratio> <R,G,B>
*/
int	parse_ambient(t_parser *p, t_line *line)
{
	t_ambient	*ambient;

	if (p->has_ambient)
		return (parse_fail(p, "ambient light (A) declared more than once"));
	if (line->count != 3)
		return (parse_fail(p, "ambient light (A) takes: ratio R,G,B"));
	ambient = &p->scene->ambient;
	if (!parse_float(line->tokens[1], &ambient->ratio)
		|| ambient->ratio < 0 || ambient->ratio > 1)
		return (parse_fail(p, "ambient ratio must be a number in [0, 1]"));
	if (!parse_color(line->tokens[2], &ambient->color))
		return (parse_fail(p, "ambient color must be R,G,B in [0, 255]"));
	p->has_ambient = 1;
	return (1);
}

/*
** C <x,y,z> <direction> <fov>
** The subject allows fov in [0, 180]; the engine clamps the degenerate
** ends itself, so they are accepted here.
*/
int	parse_camera(t_parser *p, t_line *line)
{
	t_camera	*camera;

	if (p->has_camera)
		return (parse_fail(p, "camera (C) declared more than once"));
	if (line->count != 4)
		return (parse_fail(p, "camera (C) takes: x,y,z direction fov"));
	camera = &p->scene->camera;
	if (!parse_vec3(line->tokens[1], &camera->pos))
		return (parse_fail(p, "camera position must be x,y,z"));
	if (!parse_direction(line->tokens[2], &camera->dir))
		return (parse_fail(p, "camera direction must be a non-zero "
				"vector with components in [-1, 1]"));
	if (!parse_float(line->tokens[3], &camera->fov)
		|| camera->fov < 0 || camera->fov > 180)
		return (parse_fail(p, "camera fov must be a number in [0, 180]"));
	p->has_camera = 1;
	return (1);
}

/*
** L <x,y,z> <brightness> [R,G,B]
** The color is unused in the mandatory part, so it may be left out and
** defaults to white. How many lights are allowed is up to the dispatch
** table; this only guards the array bound.
*/
int	parse_light(t_parser *p, t_line *line)
{
	t_light	*light;

	if (p->scene->light_count >= MAX_LIGHTS)
		return (parse_fail(p, "too many lights (L)"));
	if (line->count != 3 && line->count != 4)
		return (parse_fail(p, "light (L) takes: x,y,z brightness [R,G,B]"));
	light = &p->scene->light[p->scene->light_count];
	if (!parse_vec3(line->tokens[1], &light->pos))
		return (parse_fail(p, "light position must be x,y,z"));
	if (!parse_float(line->tokens[2], &light->brightness)
		|| light->brightness < 0 || light->brightness > 1)
		return (parse_fail(p, "light brightness must be a number in [0, 1]"));
	light->color = (t_color){255, 255, 255};
	if (line->count == 4 && !parse_color(line->tokens[3], &light->color))
		return (parse_fail(p, "light color must be R,G,B in [0, 255]"));
	p->scene->light_count++;
	return (1);
}
