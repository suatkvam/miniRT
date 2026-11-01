/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 19:10:19 by akivam            #+#    #+#             */
/*   Updated: 2026/11/01 20:22:26 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

/*
** Picks between two colors in a 3D checker pattern: the parity of the
** sum of the cell indices along x, y and z decides. The small offset
** keeps surfaces lying exactly on a cell border (like a plane at
** y = -2) from flickering between two cells due to float error.
*/

t_color	checker_color(t_3D_vec current_hit_point, t_color current_hit_color,
		t_color checker_color)
{
	int	sum;

	sum = (int)floorf((current_hit_point.x + 0.0001f) / CHECKER_SIZE)
		+ (int)floorf((current_hit_point.y + 0.0001f) / CHECKER_SIZE)
		+ (int)floorf((current_hit_point.z + 0.0001f) / CHECKER_SIZE);
	if (sum & 1)
		return (checker_color);
	return (current_hit_color);
}
