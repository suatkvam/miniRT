/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quadrics_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 21:16:50 by akivam            #+#    #+#             */
/*   Updated: 2026/11/01 20:28:34 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
#include <math.h>

/*
** a, b, c of the ray/quadric equation (formulas.md §16).
** w is reused: first O - origin, then its part perpendicular to the axis.
*/
static t_quadratic_coefs	calc_coefficients(t_ray ray, t_quadric quadric)
{
	t_quadratic_coefs	k;
	t_3D_vec			w;
	t_3D_vec			d_perp;
	float				dv;
	float				wv;

	w = vec3_sub(ray.origin, quadric.origin);
	dv = vec3_dot(ray.dir, quadric.axis);
	wv = vec3_dot(w, quadric.axis);
	d_perp = get_perpendicular(ray.dir, quadric.axis);
	w = get_perpendicular(w, quadric.axis);
	k.a = vec3_dot(d_perp, d_perp) - quadric.qa * dv * dv;
	k.b = 2.0f * vec3_dot(d_perp, w) - 2.0f * quadric.qa * dv * wv - quadric.qb
		* dv;
	k.c = vec3_dot(w, w) - quadric.qa * wv * wv - quadric.qb * wv - quadric.qc;
	return (k);
}

/* t in front of the ray AND hit point inside [s_min, s_max] on the axis */
static t_bool	in_range(t_ray ray, t_quadric quadric, float t)
{
	float	s;

	if (t <= EPSILON)
		return (FALSE);
	s = vec3_dot(vec3_sub(ray_at(ray, t), quadric.origin), quadric.axis);
	if (s < quadric.s_min || s > quadric.s_max)
		return (FALSE);
	return (TRUE);
}

/* a ~ 0: equation is linear, b*t + c = 0 */
static t_bool	solve_linear(t_ray ray, t_quadric quadric, t_quadratic_coefs k,
		float *t)
{
	if (fabsf(k.b) < EPSILON)
		return (FALSE);
	*t = -k.c / k.b;
	return (in_range(ray, quadric, *t));
}

/* try both roots, smaller first; first one that passes in_range wins */
t_bool	solve_quadric(t_ray ray, t_quadric quadric, float *t)
{
	t_quadratic_coefs	k;
	float				disc;
	float				t0;
	float				t1;

	k = calc_coefficients(ray, quadric);
	if (fabsf(k.a) < EPSILON)
		return (solve_linear(ray, quadric, k, t));
	disc = k.b * k.b - 4.0f * k.a * k.c;
	if (disc < 0.0f)
		return (FALSE);
	t0 = (-k.b - sqrtf(disc)) / (2.0f * k.a);
	t1 = (-k.b + sqrtf(disc)) / (2.0f * k.a);
	if (t0 > t1)
	{
		disc = t0;
		t0 = t1;
		t1 = disc;
	}
	*t = t0;
	if (in_range(ray, quadric, t0))
		return (TRUE);
	*t = t1;
	return (in_range(ray, quadric, t1));
}

/* gradient: q_perp - A*s*v - (B/2)*v, flipped to face the ray */
t_3D_vec	quadric_normal(t_quadric quadric, t_3D_vec point, t_3D_vec dir)
{
	t_3D_vec	w;
	t_3D_vec	n;
	float		s;

	w = vec3_sub(point, quadric.origin);
	s = vec3_dot(w, quadric.axis);
	n = vec3_sub(get_perpendicular(w, quadric.axis), vec3_mul(quadric.axis,
				quadric.qa * s + quadric.qb * 0.5f));
	n = vec3_normalize(n);
	if (vec3_dot(n, dir) > 0.0f)
		n = vec3_mul(n, -1.0f);
	return (n);
}
