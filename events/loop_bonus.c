/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 19:35:10 by akivam            #+#    #+#             */
/*   Updated: 2026/11/19 19:17:10 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
#include "events_bonus.h"
#include "mlx.h"
#include <math.h>
#include <unistd.h>

/*
** Sums the movement directions of the held keys. Opposite keys cancel.
*/
static t_3D_vec	key_direction(int keys, t_camera_vectors camera_vector)
{
	t_3D_vec	direction;

	direction = (t_3D_vec){0.0f, 0.0f, 0.0f};
	if (keys & KEY_FLAG_FORWARD)
		direction = vec3_add(direction, camera_vector.forward);
	if (keys & KEY_FLAG_BACK)
		direction = vec3_sub(direction, camera_vector.forward);
	if (keys & KEY_FLAG_RIGHT)
		direction = vec3_add(direction, camera_vector.right);
	if (keys & KEY_FLAG_LEFT)
		direction = vec3_sub(direction, camera_vector.right);
	return (direction);
}

/*
** Moves the camera by MOVE_SPEED units per second for the time dt that
** passed since the last frame, so the speed does not depend on how long
** a frame takes. The direction is normalized so diagonals are not faster.
*/
static void	update_camera(t_window_data *data, float dt)
{
	t_3D_vec	direction;

	direction = key_direction(data->view.keys,
			get_camera_vec(data->scene->camera.dir));
	if (vec3_length(direction) < EPSILON)
		return ;
	direction = vec3_normalize(direction);
	move_camera(data->scene, direction, MOVE_SPEED * dt);
	data->view.dirty = 1;
}

/*
** Block size for the next frame: 1 renders every pixel, LOW_QUALITY_STEP
** renders one ray per block. Automatic mode picks the size from the
** estimated full quality frame time, but only while a movement key is
** held or the mouse drags.
*/
static int	pick_step(t_view *view)
{
	int	step;

	if (view->quality == QUALITY_LOW)
		return (LOW_QUALITY_STEP);
	if (view->quality == QUALITY_AUTO && (view->keys || view->turning))
	{
		step = (int)ceilf(sqrtf((float)view->full_us / TARGET_FRAME_US));
		if (step < 1)
			step = 1;
		if (step > MAX_BLOCK_STEP)
			step = MAX_BLOCK_STEP;
		return (step);
	}
	return (1);
}

/*
** Renders one frame, times it for the fps counter, shows it and draws
** the overlay on top.
*/
static void	draw_frame(t_window_data *data)
{
	long	start;
	int		step;

	step = pick_step(&data->view);
	start = now_us();
	render_threads(data, step);
	data->view.frame_us = now_us() - start;
	if (data->view.keys || data->view.turning)
		data->view.average_us = (data->view.average_us * 7
				+ data->view.frame_us) / 8;
	if (!data->view.keys && !data->view.turning)
		data->view.average_us = data->view.frame_us;
	data->view.full_us = (data->view.full_us * 3 + data->view.frame_us * step
			* step) / 4;
	mlx_put_image_to_window(data->window->mlx, data->window->win,
		data->window->img, 0, 0);
	draw_overlay(data);
	data->view.dirty = 0;
}

/*
** Runs once per MLX loop turn: measures the time since the last turn,
** applies the mouse drag and the held movement keys, and redraws only
** when something changed. Without the short sleep an idle loop would use
** a whole core.
*/
int	loop_hook_bonus(t_window_data *data)
{
	long	tick;
	float	dt;

	tick = now_us();
	dt = (tick - data->view.last_tick) / 1000000.0f;
	data->view.last_tick = tick;
	if (dt > MAX_FRAME_DT)
		dt = MAX_FRAME_DT;
	turn_camera(data);
	if (data->view.keys)
	{
		update_camera(data, dt);
		move_selection(data, dt);
	}
	if (!data->view.dirty)
	{
		usleep(IDLE_SLEEP_US);
		return (0);
	}
	draw_frame(data);
	return (0);
}
