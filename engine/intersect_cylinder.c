/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:52:51 by akivam            #+#    #+#             */
/*   Updated: 2026/08/01 18:45:46 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Projects vector 'vec' onto 'axis' and subtracts the parallel
** component, returning only the part of 'vec' perpendicular to axis.
*/
t_3D_vec	get_perpendicular(t_3D_vec vec, t_3D_vec axis)
{
	float	projection_len;

	projection_len = vec3_dot(vec, axis);
	return (vec3_sub(vec, vec3_mul(axis, projection_len)));
}

/*
** Computes quadratic coefficients (a, b) and the discriminant
** for the ray-cylinder (infinite lateral surface) intersection test,
** using the axis-perpendicular components of dir and origin-center.
** discriminant = b^2 - 4ac
*/
static float	calc_discriminant(t_3D_vec dir_perp, t_3D_vec orgin_perp,
		float radius, t_quadratic *q)
{
	float	c;

	q->a = vec3_dot(dir_perp, dir_perp);
	q->b = 2 * vec3_dot(dir_perp, orgin_perp);
	c = vec3_dot(orgin_perp, orgin_perp) - (radius * radius);
	return ((q->b * q->b) - (4 * q->a * c));
}

/*
** Solves the quadratic equation for the nearest valid t.
** Returns FALSE if no real root exists (discriminant < 0)
** or if the intersection lies behind the ray origin (t < 0).
*/
static t_bool	solve_t(t_3D_vec dir_perp, t_3D_vec orgin_perp, float radius,
		float *t)
{
	t_quadratic	q;
	float		discriminant;

	discriminant = calc_discriminant(dir_perp, orgin_perp, radius, &q);
	if (discriminant < 0)
		return (FALSE);
	*t = (-q.b - sqrtf(discriminant)) / (2 * q.a);
	if (*t < 0)
		return (FALSE);
	return (TRUE);
}

/*
** Checks whether the intersection point at parameter t falls within
** the cylinder's height bounds, measured along the axis from center.
** Valid range: [-height/2, +height/2].
*/
static t_bool	is_within_height(t_ray ray, t_cylinder cylinder, float t)
{
	t_3D_vec	hit_point;
	t_3D_vec	to_hit;
	float		height_along_axis;

	hit_point = ray_at(ray, t);
	to_hit = vec3_sub(hit_point, cylinder.center);
	height_along_axis = vec3_dot(to_hit, cylinder.axis);
	if (height_along_axis < -cylinder.height / 2.0f
		|| height_along_axis > cylinder.height / 2.0f)
		return (FALSE);
	return (TRUE);
}

/*
** Tests whether a ray intersects the bounded lateral surface of a
** cylinder (cap intersections not yet applied, normal not yet computed).
** On success, fills 'hit' with intersection distance, point, and color.
*/
t_bool	intersect_cylinder(t_ray ray, t_cylinder cylinder, t_hit *hit)
{
	t_3D_vec	orgin_perp;
	t_3D_vec	dir_perp;
	float		t;

	orgin_perp = get_perpendicular(vec3_sub(ray.origin, cylinder.center),
			cylinder.axis);
	dir_perp = get_perpendicular(ray.dir, cylinder.axis);
	if (!solve_t(dir_perp, orgin_perp, cylinder.diameter / 2.0f, &t))
		return (FALSE);
	if (!is_within_height(ray, cylinder, t))
		return (FALSE);
	hit->t = t;
	hit->point = ray_at(ray, t);
	hit->normal = get_cylinder_normal(hit->point, cylinder);
	hit->color = cylinder.color;
	return (TRUE);
}
