/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ambient_lighting.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 10:24:53 by akivam            #+#    #+#             */
/*   Updated: 2026/08/03 10:38:08 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Computes the ambient lighting contribution for a hit point.
** Scales the object's color by the ambient ratio and the ambient
** light's own color (normalized from [0,255] to [0,1]).
*/
t_color	calc_ambient(t_hit hit, t_ambient ambient)
{
	t_color	result;

	result.r = hit.color.r * ambient.ratio * (ambient.color.r / 255.0f);
	result.g = hit.color.g * ambient.ratio * (ambient.color.g / 255.0f);
	result.b = hit.color.b * ambient.ratio * (ambient.color.b / 255.0f);
	return (result);
}
