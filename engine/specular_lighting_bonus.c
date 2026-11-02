/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   specular_lighting_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 16:58:39 by akivam            #+#    #+#             */
/*   Updated: 2026/11/02 18:45:27 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

/*
** Computes the specular (Phong) contribution of one light: a highlight
** in the light's own color, strongest when the reflected light ray
** points at the camera. Surfaces facing away from the light get none.
*/
t_color	calc_specular(t_hit hit, t_light light, t_3D_vec cam_pos)
{
	t_3D_vec	light_dir;
	t_3D_vec	reflect_dir;
	t_3D_vec	view_dir;
	float		factor;
	t_color		result;

	light_dir = vec3_normalize(vec3_sub(light.pos, hit.point));
	view_dir = vec3_normalize(vec3_sub(cam_pos, hit.point));
	if (vec3_dot(hit.normal, light_dir) <= 0.0f)
		return ((t_color){0, 0, 0});
	reflect_dir = vec3_sub(vec3_mul(hit.normal,
				2.0f * vec3_dot(hit.normal, light_dir)), light_dir);
	factor = powf(maxf(0.0f, vec3_dot(view_dir, reflect_dir)), SHININESS)
		* SPECULAR_STRENGTH;
	result.r = light.color.r * light.brightness * factor;
	result.g = light.color.g * light.brightness * factor;
	result.b = light.color.b * light.brightness * factor;
	return (result);
}
