/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 00:53:22 by harici            #+#    #+#             */
/*   Updated: 2026/08/15 23:14:30 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mlx/mlx.h"
#include "events.h"

/*
** ESC ends the event loop instead of exiting outright, so mlx_loop()
** returns to its caller and teardown happens on the normal path.
*/
static int	key_press(int keycode, t_window *window)
{
	if (keycode == KEY_ESC)
		mlx_loop_end(window->mlx);
	return (0);
}

/*
** Fires when the window manager's close button is used. MiniLibX routes
** the WM_DELETE_WINDOW ClientMessage to the DestroyNotify hook.
*/
static int	close_hook(t_window *window)
{
	mlx_loop_end(window->mlx);
	return (0);
}

/*
** X does not keep the window's contents, and mlx_put_image_to_window is a
** one-shot blit. Without this the window comes back blank after being
** minimised or covered. Re-blitting the existing image is cheap; the
** scene is not traced again.
*/
static int	on_expose(t_window *window)
{
	mlx_put_image_to_window(window->mlx, window->win, window->img, 0, 0);
	return (0);
}

/*
** Registers the ways the user can quit, plus the redraw handler. Must be
** called after the window exists and before mlx_loop().
*/
void	setup_hooks(t_window *window)
{
	mlx_hook(window->win, KEY_PRESS, KEY_PRESS_MASK, key_press, window);
	mlx_hook(window->win, DESTROY_NOTIFY, DEFAULT_MASK, close_hook, window);
	mlx_hook(window->win, EXPOSE, EXPOSE_MASK, on_expose, window);
}
