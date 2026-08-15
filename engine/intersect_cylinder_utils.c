/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder_utils.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 18:59:20 by akivam            #+#    #+#             */
/*   Updated: 2026/08/15 19:17:29 by akivam           ###   ########.fr       */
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
t_bool	solve_t(t_3D_vec dir_perp, t_3D_vec orgin_perp, float radius, float *t)
{
	t_quadratic	q;
	float		discriminant;

	discriminant = calc_discriminant(dir_perp, orgin_perp, radius, &q);
	if (fabsf(q.a) < EPSILON)
		return (FALSE);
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
t_bool	is_within_height(t_ray ray, t_cylinder cylinder, float t)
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
