/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quadric_shapes_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 00:58:59 by akivam            #+#    #+#             */
/*   Updated: 2026/11/01 01:47:58 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

/* cone: apex at origin, r(s) = k*s, k = (d/2)/h, s in [0, h] */
t_quadric	cone_to_quadric(t_cone cone)
{
	t_quadric	quadric;
	float		k;
	
	k = (cone.diameter / 2.0f) / cone.height;
	quadric.origin = cone.apex;
	quadric.axis = vec3_normalize(cone.axis);
	quadric.qa = k * k;
	quadric.qb = 0.0f;
	quadric.qc = 0.0f;
	quadric.s_min = 0.0f;
	quadric.s_max = cone.height;
	quadric.color = cone.color;
	return (quadric);
}

/* hyperboloid: r(s)^2 = r0^2 + slope^2 * s^2, s in [-h/2, h/2] */
t_quadric	hyperboloid_to_quadric(t_hyperboloid hyperboloid)
{
	t_quadric	quadric;
	float		r0;
	
	r0 = hyperboloid.diameter / 2.0f;
	quadric.origin = hyperboloid.center;
	quadric.axis = vec3_normalize(hyperboloid.axis);
	quadric.qa = hyperboloid.slope * hyperboloid.slope;
	quadric.qb = 0.0f;
	quadric.qc = r0 * r0;
	quadric.s_max = hyperboloid.height / 2.0f;
	quadric.s_min = -quadric.s_max;
	quadric.color = hyperboloid.color;

	return (quadric);
}

/* paraboloid: r(s)^2 = k*s, k = (d/2)^2 / h, s in [0, h] */
t_quadric	paraboloid_to_quadric(t_paraboloid paraboloid)
{
	t_quadric	quadric;
	float		r;
	r = paraboloid.diameter / 2.0f;
	quadric.origin = paraboloid.vertex;
	quadric.axis = vec3_normalize(paraboloid.axis);
	quadric.qa = 0.0f;
	quadric.qb = (r * r) / paraboloid.height;
	quadric.qc = 0.0f;
	quadric.s_min = 0.0f;
	quadric.s_max = paraboloid.height;
	quadric.color = paraboloid.color;
	return(quadric);
}
