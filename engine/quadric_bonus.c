/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quadric_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 21:16:50 by akivam            #+#    #+#             */
/*   Updated: 2026/10/31 21:22:37 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
#include <math.h>

/*
** a, b, c of the ray/quadric equation (formulas.md §16).
** w is reused: first O - origin, then its part perpendicular to the axis.
*/
// static t_quadratic calc_coefficients(t_ray ray, t_quadric q)
// {
// 	t_quadratic	k;
// 	t_3D_vec	w;
// 	t_3D_vec	d_perp;
// 	float		dv;
// 	float		wv;

// 	w = vec3_sub(ray.origin, q.origin);
	
// }