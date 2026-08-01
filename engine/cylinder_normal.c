/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_normal.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 18:42:12 by akivam            #+#    #+#             */
/*   Updated: 2026/08/01 18:44:02 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Computes the outward-facing normal at a point on the cylinder's
** lateral surface: the axis-perpendicular component of the vector
** from the cylinder's center to the hit point, normalized.
*/
t_3D_vec	get_cylinder_normal(t_3D_vec hit_point, t_cylinder cylinder)
{
	t_3D_vec	to_hit;

	to_hit = vec3_sub(hit_point, cylinder.center);
	return (vec3_normalize(get_perpendicular(to_hit, cylinder.axis)));
}
