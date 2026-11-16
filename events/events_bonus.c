/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:46:11 by akivam            #+#    #+#             */
/*   Updated: 2026/11/16 19:38:51 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mlx/mlx.h"
#include "events_bonus.h"
#include "engine_settings_bonus.h"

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
** Registers the bonus hooks: key press and release (held-key movement),
** the mouse (drag to look around), expose, the window-close button, and
** the per-turn loop hook that moves the camera and draws. Must be called
** after the window exists and before mlx_loop().
*/
void	setup_hooks_bonus(t_window_data *data)
{
	mlx_hook(data->window->win, KEY_PRESS, KEY_PRESS_MASK,
		key_press_bonus, data);
	mlx_hook(data->window->win, KEY_RELEASE, KEY_RELEASE_MASK,
		key_release, data);
	mlx_hook(data->window->win, FOCUS_OUT, FOCUS_CHANGE_MASK,
		focus_out_hook, data);
	mlx_hook(data->window->win, EXPOSE, EXPOSE_MASK,
		expose_hook, data);
	mlx_hook(data->window->win, DESTROY_NOTIFY, DEFAULT_MASK,
		close_hook_bonus, data);
	mlx_loop_hook(data->window->mlx, loop_hook_bonus, data);
}
