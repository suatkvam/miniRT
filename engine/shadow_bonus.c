/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 21:20:21 by akivam            #+#    #+#             */
/*   Updated: 2026/11/10 21:36:15 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

/*
** True as soon as any object is hit closer than max_dist. A shadow only
** needs to know that something is in the way, so unlike intersect_scene
** this stops at the first blocker, never looks for the nearest one and
** skips the texture work (checker, bump) that only matters for colors.
*/
static t_bool	is_blocked(t_ray ray, t_scene *scene, float max_dist)
{
	t_hit				hit;
	t_intersect_func	func;
	int					i;

	i = 0;
	while (i < scene->obj_count)
	{
		func = get_intersect_func(scene->objects[i].type);
		if (func(ray, scene->objects[i], &hit) && hit.t < max_dist)
			return (TRUE);
		i++;
	}
	return (FALSE);
}

/*
** Casts a shadow ray from the hit point (offset along the normal to
** avoid self-intersection) toward the light. Returns TRUE if any object
** blocks the path before reaching the light.
*/
t_bool	is_in_shadow(t_hit hit, t_light light, t_scene *scene)
{
	t_3D_vec	shadow_origin;
	t_3D_vec	to_light;
	t_ray		shadow_ray;

	shadow_origin = vec3_add(hit.point, vec3_mul(hit.normal, EPSILON));
	to_light = vec3_sub(light.pos, shadow_origin);
	shadow_ray = init_ray(shadow_origin, vec3_normalize(to_light));
	return (is_blocked(shadow_ray, scene, vec3_length(to_light)));
}
