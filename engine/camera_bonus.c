/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:40:03 by akivam            #+#    #+#             */
/*   Updated: 2026/08/21 21:09:37 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"

void	move_camera(t_scene *scene, t_3D_vec direction, float speed)
{
	scene->camera.pos = vec3_add(scene->camera.pos, vec3_mul(direction, speed));
}
