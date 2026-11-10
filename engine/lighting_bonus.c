/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 17:13:06 by akivam            #+#    #+#             */
/*   Updated: 2026/11/10 20:58:56 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

/*
** True when the light can reach the hit point: the surface has to face
** it, otherwise diffuse and specular are zero anyway and the shadow ray
** can be skipped, and nothing may block the way.
*/
static t_bool	light_reaches(t_hit hit, t_light light, t_scene *scene)
{
	t_3D_vec	light_direction;

	light_direction = vec3_normalize(vec3_sub(light.pos, hit.point));
	if (vec3_dot(hit.normal, light_direction) <= 0.0f)
		return (FALSE);
	return (!is_in_shadow(hit, light, scene));
}

/*
** Clamps each color channel to the valid [0, 255] range,
** preventing overflow when ambient + diffuse contributions
** from multiple lights add up past white.
*/
static t_color	clamp_color(t_color color)
{
	if (color.r > 255)
		color.r = 255;
	if (color.g > 255)
		color.g = 255;
	if (color.b > 255)
		color.b = 255;
	return (color);
}

/*
** Computes the total Phong lighting at a hit point: ambient plus,
** for every unshadowed light, its diffuse and specular contributions.
*/
t_color	calc_lighting(t_hit hit, t_scene *scene)
{
	t_color	result;
	t_color	diffuse;
	t_color	specular;
	int		i;

	i = 0;
	result = calc_ambient(hit, scene->ambient);
	while (i < scene->light_count)
	{
		if (light_reaches(hit, scene->light[i], scene))
		{
			diffuse = calc_diffuse(hit, scene->light[i]);
			specular = calc_specular(hit, scene->light[i], scene->camera.pos);
			result.r += diffuse.r + specular.r;
			result.g += diffuse.g + specular.g;
			result.b += diffuse.b + specular.b;
		}
		i++;
	}
	return (clamp_color(result));
}
