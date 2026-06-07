/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 22:06:23 by akivam            #+#    #+#             */
/*   Updated: 2026/06/07 22:07:41 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef	ENGINE_H
#define	ENGINE_H

#include "types.h"

/*Ray*/

/*Ray - origin point and normalize direction*/
typedef struct s_ray
{
	t_3D_vec	origin;
	t_3D_vec	dir;
}	t_ray;

/*Hit - intersection result, distance, point, nomrmal, color*/
typedef struct s_hit
{
	float		t;
	t_3D_vec	point;
	t_3D_vec	normal;
	t_color		color;
}	t_hit;

#endif