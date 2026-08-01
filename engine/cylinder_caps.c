/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_caps.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 18:53:01 by akivam            #+#    #+#             */
/*   Updated: 2026/08/01 20:54:34 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Tests whether a ray intersects one of the cylinder's disk-shaped caps.
** 'sign' selects which cap: +1 for top, -1 for bottom.
** Returns FALSE if the ray is parallel to the cap, hits behind the
** origin, or the hit point falls outside the cap's radius.
*/
static t_bool	intersect_cap(t_ray ray, t_cylinder cylinder,
			float sign, float *t)
{
	t_3D_vec	cap_center;
	t_3D_vec	normal;
	float		denom;

	cap_center = vec3_add(cylinder.center,
			vec3_mul(cylinder.axis, sign * cylinder.height / 2.0f));
	normal = vec3_mul(cylinder.axis, sign);
	denom = vec3_dot(ray.dir, normal);
	if (fabsf(denom) < EPSILON)
		return (FALSE);
	*t = vec3_dot(vec3_sub(cap_center, ray.origin), normal) / denom;
	if (*t < 0)
		return (FALSE);
	if (vec3_length(vec3_sub(ray_at(ray, *t),
				cap_center)) > cylinder.diameter / 2.0f)
		return (FALSE);
	return (TRUE);
}

/*
** Tests both caps (top and bottom) of the cylinder and returns the
** nearest valid intersection, if any. Fills 't' and 'is_top' so the
** caller can compute the correct point/normal.
*/
t_bool	intersect_caps(t_ray ray, t_cylinder cylinder, t_cap_hit *cap)
{
	float	t_top;
	float	t_bottom;
	t_bool	hit_top;
	t_bool	hit_bottom;

	hit_top = intersect_cap(ray, cylinder, 1.0f, &t_top);
	hit_bottom = intersect_cap(ray, cylinder, -1.0f, &t_bottom);
	if (!hit_top && !hit_bottom)
		return (FALSE);
	if (hit_top && (!hit_bottom || t_top < t_bottom))
	{
		cap->t = t_top;
		cap->is_top = TRUE;
	}
	else
	{
		cap->t = t_bottom;
		cap->is_top = FALSE;
	}
	return (TRUE);
}
