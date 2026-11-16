/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_turn_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 18:54:22 by akivam            #+#    #+#             */
/*   Updated: 2026/11/16 19:34:39 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "events_bonus.h"
#include "engine_bonus.h"

/*
** Mouse look: turns the camera by the distance the pointer is from the
** window center, then puts the pointer back on the center. Asking for the
** position once per frame (instead of using motion events) means a slow
** frame cannot make old events count twice. While the pointer is moving
** `turning` is set, so the automatic quality mode can draw low quality
** frames, and one more redraw is asked for when it stops.
*/
void	turn_camera(t_window_data *data)
{
	int	dx;
	int	dy;
	int	moved;

	if (!data->view.mouse_look)
		return ;
	mlx_mouse_get_pos(data->window->mlx, data->window->win, &dx, &dy);
	dx -= WIDTH / 2;
	dy -= HEIGHT / 2;
	moved = (dx != 0 || dy != 0);
	if (moved)
	{
		mlx_mouse_move(data->window->mlx, data->window->win,
			WIDTH / 2, HEIGHT / 2);
		rotate_camera(data->scene, dx * MOUSE_SENSITIVITY,
			dy * MOUSE_SENSITIVITY);
	}
	if (moved || data->view.turning)
		data->view.dirty = 1;
	data->view.turning = moved;
}

/*
** Switches mouse look on or off. On: the cursor is hidden and put on the
** window center. Off: the cursor comes back.
*/
void	toggle_mouse_look(t_window_data *data)
{
	data->view.mouse_look = !data->view.mouse_look;
	data->view.turning = 0;
	if (data->view.mouse_look)
	{
		mlx_mouse_hide(data->window->mlx, data->window->win);
		mlx_mouse_move(data->window->mlx, data->window->win,
			WIDTH / 2, HEIGHT / 2);
	}
	else
		mlx_mouse_show(data->window->mlx, data->window->win);
	data->view.dirty = 1;
}

/*
** The window lost the keyboard focus (for example alt-tab): give the
** pointer back, otherwise it would stay locked to the window.
*/
int	focus_out_hook(t_window_data *data)
{
	if (data->view.mouse_look)
		toggle_mouse_look(data);
	return (0);
}
