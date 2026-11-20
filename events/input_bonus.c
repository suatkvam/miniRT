/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 19:35:07 by akivam            #+#    #+#             */
/*   Updated: 2026/11/19 18:57:18 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "events_bonus.h"
#include "mlx.h"

/*
** One-shot keys: Q cycles the quality mode, F shows or hides the fps
** overlay, H the key help, T steps the thread count, M switches the mouse
** look and TAB selects the next object or light. Each one asks for a
** redraw so the change shows up at once.
*/
static void	toggle_option(t_window_data *data, int keycode)
{
	if (keycode == KEY_Q)
	{
		data->view.quality = (data->view.quality + 1) % QUALITY_COUNT;
		data->view.dirty = 1;
	}
	else if (keycode == KEY_F)
	{
		data->view.show_fps = !data->view.show_fps;
		data->view.dirty = 1;
	}
	else if (keycode == KEY_H)
	{
		data->view.show_help = !data->view.show_help;
		data->view.dirty = 1;
	}
	else if (keycode == KEY_T)
	{
		cycle_threads(&data->view);
		data->view.dirty = 1;
	}
	else if (keycode == KEY_M)
		toggle_mouse_look(data);
	else if (keycode == KEY_TAB)
		select_next(data);
}

/*
** A key went down: ESC ends the loop, movement keys (camera and object)
** are remembered as held, option keys are handled. Nothing is rendered
** here; the loop hook moves things and draws.
*/
int	key_press_bonus(int keycode, t_window_data *data)
{
	if (keycode == KEY_ESC)
		mlx_loop_end(data->window->mlx);
	data->view.keys |= key_to_flag(keycode);
	toggle_option(data, keycode);
	return (0);
}

/*
** A movement key went up: forget it and redraw, so the automatic quality
** mode can replace the last low quality frame with a full one.
*/
int	key_release(int keycode, t_window_data *data)
{
	int	flag;

	flag = key_to_flag(keycode);
	if (!flag)
		return (0);
	data->view.keys &= ~flag;
	data->view.dirty = 1;
	return (0);
}

/*
** The window was uncovered or shown: the loop hook does not redraw an
** unchanged scene, so ask for a frame.
*/
int	expose_hook(t_window_data *data)
{
	data->view.dirty = 1;
	return (0);
}
