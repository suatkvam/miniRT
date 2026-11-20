/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   object_move_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:00:56 by akivam            #+#    #+#             */
/*   Updated: 2026/11/20 22:07:12 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "events_bonus.h"
#include "engine_bonus.h"

/*
** Sums the directions of the held object keys, as seen from the camera:
** left and right are the camera's sides, forward and back run along the
** floor in the direction the camera looks, up and down are the world's
** vertical axis. Opposite keys cancel.
*/

static t_3D_vec object_direction(int keys, t_camera_vectors camera_vector)
{
	t_3D_vec	direction;
	t_3D_vec	ahead;

	ahead = vec3_normalize((t_3D_vec){camera_vector.forward.x, 0.0f,
			camera_vector.forward.z});
	direction = (t_3D_vec){0.0f, 0.0f, 0.0f};
	if (keys & KEY_FLAG_OBJ_RIGHT)
		direction = vec3_add(direction, camera_vector.right);
	if (keys & KEY_FLAG_OBJ_LEFT)
		direction = vec3_sub(direction, camera_vector.right);
	if (keys & KEY_FLAG_OBJ_FORWARD)
		direction = vec3_add(direction, ahead);
	if (keys & KEY_FLAG_OBJ_BACK)
		direction = vec3_sub(direction, ahead);
	if (keys & KEY_FLAG_OBJ_UP)
		direction = vec3_add(direction, (t_3D_vec){0.0f, 1.0f, 0.0f});
	if (keys & KEY_FLAG_OBJ_DOWN)
		direction = vec3_sub(direction, (t_3D_vec){0.0f, 1.0f, 0.0f});
	return (direction);
}

/*
** Moves the selected object or light by OBJECT_SPEED units per second for
** the time dt since the last frame. The shadows follow by themselves: the
** scene is traced again from scratch for every frame.
*/
void	move_selection(t_window_data *data, float dt)
{
	t_3D_vec	direction;
 
	if (data->view.selected == 0)
		return ;
	direction = object_direction(data->view.keys,
			get_camera_vec(data->scene->camera.dir));
	if (vec3_length(direction) < EPSILON)
		return ;
	direction = vec3_normalize(direction);
	move_selected(data->scene, data->view.selected,
		vec3_mul(direction, OBJECT_SPEED * dt));
	data->view.dirty = 1;
}
 
/*
** TAB: select the next object or light and redraw so the overlay line
** changes at once.
*/
void	select_next(t_window_data *data)
{
	data->view.selected = next_selection(data->scene, data->view.selected);
	data->view.dirty = 1;
}
