/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   generate_ray.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 17:44:08 by akivam            #+#    #+#             */
/*   Updated: 2026/07/30 19:33:38 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"

/*
** Converts pixel coordinates to Normalized Device Coordinates (NDC),
** mapping the screen to a [-1, 1] range centered at the origin.
*/
t_3D_vec	get_ndc(int x, int y)
{
	t_3D_vec	ndc;

	ndc.x = (2.0f * ((float)x + 0.5f) / (float)WIDTH) - 1.0f;
	ndc.y = 1.0f - (2.0f * ((float)y + 0.5f) / (float)HEIGHT);
	ndc.z = 0.0f;
	return (ndc);
}

/*
** Computes viewport dimensions (width and height) from the camera's FOV.
*/
t_viewport	get_viewport(float fov)
{
	t_viewport	viewport;

	viewport.height = get_viewport_height(fov);
	viewport.width = get_viewport_width(fov);
	return (viewport);
}

/*
** Generates a ray from the camera through the given pixel (x, y),
** using the camera's basis vectors to map the pixel onto the viewport.
*/
t_ray	generate_ray(int x, int y, t_camera camera, t_camera_vectors cam_vec)
{
	t_3D_vec	ndc;
	t_3D_vec	viewport_points;
	t_viewport	viewport;

	ndc = get_ndc(x, y);
	viewport = get_viewport(camera.fov);
	viewport_points = vec3_add(camera.pos, cam_vec.forward);
	viewport_points = vec3_add(viewport_points,
			vec3_mul(cam_vec.right, ndc.x * (viewport.width / 2.0f)));
	viewport_points = vec3_add(viewport_points,
			vec3_mul(cam_vec.up, ndc.y * (viewport.height / 2.0f)));
	return (init_ray(camera.pos, vec3_sub(viewport_points, camera.pos)));
}
