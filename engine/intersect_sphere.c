/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_sphere.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 21:36:41 by akivam            #+#    #+#             */
/*   Updated: 2026/08/15 19:20:35 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Computes the discriminant of the ray-sphere intersection equation.
** Also outputs 'a' and 'b' coefficients (needed later to compute t).
** discriminant = b^2 - 4ac
*/
static float	calc_discriminant(t_ray ray, t_sphere sphere,
	float *a, float *b)
{
	t_3D_vec	origin_cen;
	float		radius;
	float		c;

	origin_cen = vec3_sub(ray.origin, sphere.center);
	radius = sphere.diameter / 2;
	*a = vec3_dot(ray.dir, ray.dir);
	*b = 2 * vec3_dot(ray.dir, origin_cen);
	c = vec3_dot(origin_cen, origin_cen) - (radius * radius);
	return ((*b * *b) - (4 * (*a) * c));
}

/*
** Tests whether a ray intersects a sphere.
** On success, fills 'hit' with intersection distance, point, normal, color.
** Returns TRUE if intersection found (t > 0), FALSE otherwise.
*/
t_bool	intersect_sphere(t_ray ray, t_sphere sphere, t_hit *hit)
{
	float	a;
	float	b;
	float	discriminant;
	float	t;

	if (sphere.diameter <= 0.0f)
		return (FALSE);
	discriminant = calc_discriminant(ray, sphere, &a, &b);
	if (discriminant < 0)
		return (FALSE);
	t = (-b - sqrtf(discriminant)) / (2 * a);
	if (t < 0)
		return (FALSE);
	hit->t = t;
	hit->point = ray_at(ray, t);
	hit->normal = vec3_normalize(vec3_sub(hit->point, sphere.center));
	hit->color = sphere.color;
	return (TRUE);
}
