/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:46:11 by akivam            #+#    #+#             */
/*   Updated: 2026/11/02 18:50:07 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mlx/mlx.h"
#include "events_bonus.h"
#include "engine_settings_bonus.h"

/*
** Handles a single key press: ESC ends the loop, WASD moves the
** camera along its forward/right basis vectors. After any movement,
** the scene is re-rendered and blitted to the window immediately.
*/
static int	key_press_bonus(int keycode, t_window_data *data)
{
	t_camera_vectors	cam_vec;

	cam_vec = get_camera_vec(data->scene->camera.dir);
	if (keycode == KEY_ESC)
		mlx_loop_end(data->window->mlx);
	else if (keycode == KEY_W || keycode == KEY_UP)
		data->scene->camera.pos = vec3_add(data->scene->camera.pos,
				vec3_mul(cam_vec.forward, MOVE_SPEED));
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		data->scene->camera.pos = vec3_sub(data->scene->camera.pos,
				vec3_mul(cam_vec.forward, MOVE_SPEED));
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		data->scene->camera.pos = vec3_sub(data->scene->camera.pos,
				vec3_mul(cam_vec.right, MOVE_SPEED));
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		data->scene->camera.pos = vec3_add(data->scene->camera.pos,
				vec3_mul(cam_vec.right, MOVE_SPEED));
	render_scene(data->window, data->scene);
	mlx_put_image_to_window(data->window->mlx, data->window->win,
		data->window->img, 0, 0);
	return (0);
}

/*
** Fires when the window manager's close button is used, ending the
** event loop so teardown happens on the normal path.
*/
static int	close_hook_bonus(t_window_data *data)
{
	mlx_loop_end(data->window->mlx);
	return (0);
}

/*
** Registers bonus event hooks: key presses (movement + quit) and the
** window-close button. Must be called after the window exists and
** before mlx_loop().
*/
void	setup_hooks_bonus(t_window_data *data)
{
	mlx_hook(data->window->win, KEY_PRESS, KEY_PRESS_MASK,
		key_press_bonus, data);
	mlx_hook(data->window->win, DESTROY_NOTIFY, DEFAULT_MASK,
		close_hook_bonus, data);
}
