/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:52:51 by akivam            #+#    #+#             */
/*   Updated: 2026/12/19 01:13:46 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** The normal of every hit faces the ray, so a surface seen from inside
** the cylinder is lit like one seen from outside.
*/
static void	face_ray(t_ray ray, t_hit *hit)
{
	if (vec3_dot(hit->normal, ray.dir) > 0)
		hit->normal = vec3_negate(hit->normal);
}

/*
** Fills 'hit' using the lateral-surface intersection at parameter t.
*/
static void	fill_side_hit(t_ray ray, t_cylinder cylinder, float t, t_hit *hit)
{
	hit->t = t;
	hit->point = ray_at(ray, t);
	hit->normal = get_cylinder_normal(hit->point, cylinder);
	face_ray(ray, hit);
	hit->color = cylinder.color;
}

/*
** Fills 'hit' using a cap intersection. Normal is the cylinder's axis
** (top cap) or its inverse (bottom cap), since caps are flat disks.
*/
static void	fill_cap_hit(t_ray ray, t_cylinder cylinder, t_cap_hit cap,
		t_hit *hit)
{
	hit->t = cap.t;
	hit->point = ray_at(ray, cap.t);
	if (cap.is_top)
		hit->normal = cylinder.axis;
	else
		hit->normal = vec3_negate(cylinder.axis);
	face_ray(ray, hit);
	hit->color = cylinder.color;
}

/*
** Finds the nearest point of the lateral surface that is in front of the
** ray and inside the height range. The near root is tried first. When it
** is behind the origin (the ray starts inside the cylinder) or cut off by
** the height, the far root is the one that counts.
*/
static t_bool	find_side_hit(t_ray ray, t_cylinder cylinder, float *t_side)
{
	t_3D_vec	orgin_perp;
	t_3D_vec	dir_perp;
	float		roots[2];
	int			i;

	orgin_perp = get_perpendicular(vec3_sub(ray.origin, cylinder.center),
			cylinder.axis);
	dir_perp = get_perpendicular(ray.dir, cylinder.axis);
	if (!solve_t(dir_perp, orgin_perp, cylinder.diameter / 2.0f, roots))
		return (FALSE);
	i = 0;
	while (i < 2)
	{
		if (roots[i] >= 0 && is_within_height(ray, cylinder, roots[i]))
		{
			*t_side = roots[i];
			return (TRUE);
		}
		i++;
	}
	return (FALSE);
}

/*
** Tests whether a ray intersects a cylinder (lateral surface and/or
** caps) and returns the nearest valid intersection.
** On success, fills 'hit' with intersection distance, point,
** normal, and color.
*/
t_bool	intersect_cylinder(t_ray ray, t_cylinder cylinder, t_hit *hit)
{
	float		t_side;
	t_cap_hit	cap;
	t_bool		has_side;

	if (cylinder.diameter <= 0.0f || cylinder.height <= 0.0f)
		return (FALSE);
	has_side = find_side_hit(ray, cylinder, &t_side);
	if (!intersect_caps(ray, cylinder, &cap))
	{
		if (!has_side)
			return (FALSE);
		fill_side_hit(ray, cylinder, t_side, hit);
		return (TRUE);
	}
	if (has_side && t_side < cap.t)
		fill_side_hit(ray, cylinder, t_side, hit);
	else
		fill_cap_hit(ray, cylinder, cap, hit);
	return (TRUE);
}
