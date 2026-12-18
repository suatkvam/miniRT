/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_sphere.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 21:36:41 by akivam            #+#    #+#             */
/*   Updated: 2026/12/19 01:12:50 by akivam           ###   ########.fr       */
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
** Picks the nearest root that lies in front of the ray. From outside the
** sphere that is the near root; from inside the near root is behind the
** origin and the far root is the inner wall.
*/
static t_bool	pick_root(float a, float b, float discriminant, float *t)
{
	float	root;

	root = sqrtf(discriminant);
	*t = (-b - root) / (2 * a);
	if (*t >= 0)
		return (TRUE);
	*t = (-b + root) / (2 * a);
	if (*t < 0)
		return (FALSE);
	return (TRUE);
}

/*
** Tests whether a ray intersects a sphere.
** On success, fills 'hit' with intersection distance, point, normal, color.
** The normal always faces the ray, so the inside of the sphere is lit too.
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
	if (!pick_root(a, b, discriminant, &t))
		return (FALSE);
	hit->t = t;
	hit->point = ray_at(ray, t);
	hit->normal = vec3_normalize(vec3_sub(hit->point, sphere.center));
	if (vec3_dot(hit->normal, ray.dir) > 0)
		hit->normal = vec3_negate(hit->normal);
	hit->color = sphere.color;
	return (TRUE);
}
