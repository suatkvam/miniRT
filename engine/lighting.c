/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 10:23:44 by akivam            #+#    #+#             */
/*   Updated: 2026/08/15 19:16:51 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Clamps each color channel to the valid [0, 255] range,
** preventing overflow when ambient + diffuse contributions
** from multiple lights add up past white.
*/
static t_color	clamp_color(t_color color)
{
	if (color.r > 255)
		color.r = 255;
	if (color.g > 255)
		color.g = 255;
	if (color.b > 255)
		color.b = 255;
	return (color);
}

/*
** Computes the total lighting at a hit point: the scene's ambient
** contribution plus the diffuse contribution from every light in
** the scene, summed together.
*/
t_color	calc_lighting(t_hit hit, t_scene *scene)
{
	t_color	result;
	t_color	diffuse;
	int		i;

	i = 0;
	result = calc_ambient(hit, scene->ambient);
	while (i < scene->light_count)
	{
		if (!is_in_shadow(hit, scene->light[i], scene))
		{
			diffuse = calc_diffuse(hit, scene->light[i]);
			result.r += diffuse.r;
			result.g += diffuse.g;
			result.b += diffuse.b;
		}
		i++;
	}
	return (clamp_color(result));
}
