/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diffuse_lighting.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 10:32:29 by akivam            #+#    #+#             */
/*   Updated: 2026/08/03 17:53:36 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Computes the diffuse (Lambertian) lighting contribution for a hit
** point: brighter when the surface normal faces the light directly,
** darker (down to zero) as the angle to the light increases.
** diffuse_factor = max(0, dot(normal, light_direction))
*/
t_color	calc_diffuse(t_hit hit, t_light light)
{
	t_3D_vec	light_dir;
	float		diffuse_factor;
	t_color		result;

	light_dir = vec3_normalize(vec3_sub(light.pos, hit.point));
	diffuse_factor = maxf(0, vec3_dot(hit.normal, light_dir));
	result.r = hit.color.r * (light.color.r / 255.0f) * light.brightness
		* diffuse_factor;
	result.g = hit.color.g * (light.color.g / 255.0f) * light.brightness
		* diffuse_factor;
	result.b = hit.color.b * (light.color.b / 255.0f) * light.brightness
		* diffuse_factor;
	return (result);
}
