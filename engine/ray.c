/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 14:33:39 by akivam            #+#    #+#             */
/*   Updated: 2026/07/28 19:54:07 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "math3d.h"

/*
** Constructs a ray from an origin point and a direction vector.
** The direction is normalized so that the parameter 't' along
** the ray corresponds to actual distance traveled.
*/
t_ray	init_ray(t_3D_vec origin, t_3D_vec dir)
{
	t_ray	ray;

	ray.origin = origin;
	ray.dir = vec3_normalize(dir);
	return (ray);
}

// Returns the point on the ray at parameter t: P(t) = origin + t * direction
t_3D_vec	ray_at(t_ray ray, float t)
{
	return (vec3_add(ray.origin, vec3_mul(ray.dir, t)));
}
