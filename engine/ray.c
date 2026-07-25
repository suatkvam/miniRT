/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 14:33:39 by akivam            #+#    #+#             */
/*   Updated: 2026/07/25 14:44:07 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "math3d.h"

t_ray	create_ray(t_3D_vec origin, t_3D_vec dir)
{
	t_ray	ray;

	ray.origin = origin;
	ray.dir = vec3_normalize(dir);
	return (ray);
}
