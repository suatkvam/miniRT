/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 22:06:23 by akivam            #+#    #+#             */
/*   Updated: 2026/07/29 20:21:52 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_H
# define ENGINE_H

#include "engine_settings.h"
# include "types.h"

/*Ray*/

/*Ray - origin point and normalize direction*/
typedef struct s_ray
{
	t_3D_vec	origin;
	t_3D_vec	dir;
}	t_ray;

/* Camera local basis vectors - derived from camera.dir at render time */
typedef struct s_camera_vectors
{
	t_3D_vec	forward;
	t_3D_vec	right;
	t_3D_vec	up;
}	t_camera_vectors;

/*Hit - intersection result, distance, point, nomrmal, color*/
typedef struct s_hit
{
	float		t;
	t_3D_vec	point;
	t_3D_vec	normal;
	t_color		color;
}	t_hit;

/*ray functions*/
t_ray				create_ray(t_3D_vec origin, t_3D_vec dir);
t_3D_vec			ray_at(t_ray ray, float t);

/*camera prepare render fuction*/
t_camera_vectors	get_camera_vec(t_3D_vec dir);
float				get_viewport_height(float fov);
float				get_viewport_width(float get_viewport_height);

#endif