/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 20:56:03 by akivam            #+#    #+#             */
/*   Updated: 2026/11/02 17:57:03 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
#include <math.h>

/*
** Procedural bump: the height field is
**   h(p) = sin(f * x) + sin(f * y) + sin(f * z)
** and this is its gradient with the constant f left out (f only sets how
** dense the bumps are, it is already inside the cosines). A sum is used
** instead of a product so no surface lands on a flat spot where one of the
** sines is zero.
*/
static t_3D_vec	bump_gradient(t_3D_vec point)
{
	t_3D_vec	gradient;

	gradient.x = cosf(point.x * BUMP_FREQUENCY);
	gradient.y = cosf(point.y * BUMP_FREQUENCY);
	gradient.z = cosf(point.z * BUMP_FREQUENCY);
	return (gradient);
}

/*
** Tilts the normal against the part of the gradient that lies in the
** surface. The part along the normal is removed first, because it does
** not bend the surface, only the sideways part does.
*/
static	t_3D_vec	bump_normal(t_3D_vec point, t_3D_vec normal, float strength)
{
	t_3D_vec	gradient;
	t_3D_vec	tanget;

	gradient = bump_gradient(point);
	tanget = vec3_sub(gradient, vec3_mul(normal, vec3_dot(gradient, normal)));
	return (vec3_normalize(vec3_sub(normal, vec3_mul(tanget, strength))));
}

/*
** Applies the optional surface effects of an object to its hit: the
** checker pattern changes the color, the bump changes the normal.
** An object with bump == 0 (the default after ft_bzero) is left smooth.
*/

void	apply_texture(t_hit *hit, t_object *object)
{
	if (object->checker)
		hit->color = checker_color(hit->point, hit->color,
				object->checker_color);
	if (object->bump > 0.0f)
		hit->normal = bump_normal(hit->point, hit->normal, object->bump);
}
