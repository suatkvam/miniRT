/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 15:02:27 by akivam            #+#    #+#             */
/*   Updated: 2026/08/15 19:11:07 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Casts a shadow ray from the hit point (offset along the normal to
** avoid self-intersection) toward the light. Returns TRUE if another
** object blocks the path before reaching the light.
*/
t_bool	is_in_shadow(t_hit hit, t_light light, t_scene *scene)
{
	t_3D_vec	shadow_orig;
	t_3D_vec	light_dir;
	t_ray		shadow_ray;
	t_hit		shadow_hit;
	float		light_dis;

	shadow_orig = vec3_add(hit.point, vec3_mul(hit.normal, EPSILON));
	light_dir = vec3_normalize(vec3_sub(light.pos, shadow_orig));
	light_dis = vec3_length(vec3_sub(light.pos, shadow_orig));
	shadow_ray = init_ray(shadow_orig, light_dir);
	if ((intersect_scene(shadow_ray, scene, &shadow_hit) == TRUE)
		&& shadow_hit.t < light_dis)
		return (TRUE);
	return (FALSE);
}
