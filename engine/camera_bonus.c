/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:40:03 by akivam            #+#    #+#             */
/*   Updated: 2026/11/16 19:04:57 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
#include <math.h>

/*
** Rotates v around the unit vector axis by angle (Rodrigues' formula):
** the part along the axis stays, the rest turns in the plane around it.
*/
static t_3D_vec	rotate_around(t_3D_vec vector, t_3D_vec axis, float angle)
{
	t_3D_vec	parallel;
	t_3D_vec	rotated;

	parallel = vec3_mul(axis, vec3_dot(axis, vector));
	rotated = vec3_add(parallel, vec3_mul(vec3_sub(vector, parallel),
				cosf(angle)));
	return (vec3_add(rotated,
			vec3_mul(vec3_cross(axis, vector), sinf(angle))));
}

/*
** Turns the camera direction: yaw around the world's vertical axis, then
** pitch around the camera's own right vector. Positive yaw turns right,
** positive pitch looks down. A look that would get too close to straight
** up or down is ignored, so the view never flips over.
*/
void	rotate_camera(t_scene *scene, float yaw, float pitch)
{
	t_3D_vec	dir;

	dir = rotate_around(scene->camera.dir, (t_3D_vec){0.0f, 1.0f, 0.0f}, yaw);
	dir = rotate_around(dir, get_camera_vec(dir).right, pitch);
	if (fabsf(dir.y) < MAX_PITCH)
		scene->camera.dir = vec3_normalize(dir);
}

void	move_camera(t_scene *scene, t_3D_vec direction, float speed)
{
	scene->camera.pos = vec3_add(scene->camera.pos, vec3_mul(direction, speed));
}
