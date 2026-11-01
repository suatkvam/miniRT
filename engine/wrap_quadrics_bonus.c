/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wrap_quadrics_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 01:31:24 by akivam            #+#    #+#             */
/*   Updated: 2026/11/01 20:28:47 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

/* shared path for all three shapes: t, point, normal (color set by wrapper) */
t_bool	intersect_quadric(t_ray ray, t_quadric quadric, t_hit *hit)
{
	float	t;

	if (!solve_quadric(ray, quadric, &t))
		return (FALSE);
	hit->t = t;
	hit->point = (ray_at(ray, t));
	hit->normal = quadric_normal(quadric, hit->point, ray.dir);
	hit->color = quadric.color;
	return (TRUE);
}

t_bool	wrap_cone(t_ray ray, t_object obj, t_hit *hit)
{
	return (intersect_quadric(ray, cone_to_quadric(obj.shape.cone), hit));
}

t_bool	wrap_hyperboloid(t_ray ray, t_object obj, t_hit *hit)
{
	return (intersect_quadric(ray,
			hyperboloid_to_quadric(obj.shape.hyperboloid), hit));
}

t_bool	wrap_paraboloid(t_ray ray, t_object obj, t_hit *hit)
{
	return (intersect_quadric(ray, paraboloid_to_quadric(obj.shape.paraboloid),
			hit));
}
