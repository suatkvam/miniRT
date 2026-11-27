/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_plane.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 21:49:53 by akivam            #+#    #+#             */
/*   Updated: 2026/11/26 16:34:37 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

t_bool	intersect_plane(t_ray ray, t_plane plane, t_hit *hit)
{
	float	denominator;
	float	t;

	denominator = vec3_dot(ray.dir, plane.normal);
	if (fabsf(denominator) < EPSILON)
		return (FALSE);
	t = vec3_dot(vec3_sub(plane.point, ray.origin), plane.normal) / denominator;
	if (t < 0)
		return (FALSE);
	hit->t = t;
	hit->point = ray_at(ray, t);
	hit->normal = plane.normal;
	if (denominator > 0)
		hit->normal = vec3_negate(plane.normal);
	hit->color = plane.color;
	return (TRUE);
}
