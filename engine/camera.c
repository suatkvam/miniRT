/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 18:58:40 by akivam            #+#    #+#             */
/*   Updated: 2026/12/15 22:22:37 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Computes the viewport's full height at a distance of 1 unit
** from the camera, based on the horizontal FOV (in degrees).
** viewport_height = 2 * tan(fov_in_radians / 2)
*/
static float	deg_to_rad(float degree)
{
	return (degree * M_PI / 180.0f);
}

/*
** Derives camera's local basis vectors (forward, right, up)
** from the camera's view direction.
** Uses world-up (0, 1, 0) as reference to compute right via cross product.
*/
t_camera_vectors	get_camera_vec(t_3D_vec dir)
{
	t_camera_vectors	camera_vec;
	t_3D_vec			world_up;

	if (fabsf(dir.y) > 0.999f)
		world_up = (t_3D_vec){1.0f, 0.0f, 0.0f};
	else
		world_up = (t_3D_vec){0.0f, 1.0f, 0.0f};
	camera_vec.forward = vec3_normalize(dir);
	camera_vec.right = vec3_normalize(vec3_cross(world_up, camera_vec.forward));
	camera_vec.up = vec3_cross(camera_vec.forward, camera_vec.right);
	return (camera_vec);
}

/*
** Clamps FOV to a safe range, avoiding degenerate viewport geometry:
** near 0 collapses all rays to a point, near/at 180 makes tan()
** approach infinity (undefined at exactly 90° half-angle).
*/
static float	clamp_fov(float fov)
{
	if (fov < 1.0f)
		return (1.0f);
	if (fov > 179.0f)
		return (179.0f);
	return (fov);
}

/*
** Computes the viewport's full width at a distance of 1 unit
** from the camera, based on the horizontal FOV (in degrees).
** viewport_width = 2 * tan(fov_in_radians / 2)
*/
float	get_viewport_width(float get_viewport_height)
{
	get_viewport_height = clamp_fov(get_viewport_height);
	return (2 * tanf(deg_to_rad(get_viewport_height) / 2));
}

/*
** The height follows from the width and the aspect ratio of the window.
** viewport_height = viewport_width * (HEIGHT / WIDTH)
*/
float	get_viewport_height(float fov)
{
	return (get_viewport_width(fov) * (HEIGHT / (float)WIDTH));
}
