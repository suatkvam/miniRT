/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 21:36:31 by akivam            #+#    #+#             */
/*   Updated: 2026/11/06 22:03:51 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render_bonus.h"
#include "engine_settings_bonus.h"
#include "libft.h"
#include "mlx.h"
#include "garbage_collector.h"
#include <sys/time.h>

/*
** Current time in microseconds, used for frame timing.
*/
long	now_us(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000000L + time.tv_usec);
}

/*
** Starting state of the view: nothing held, first frame due, overlay on,
** quality on automatic.
*/
void	init_view(t_view *view)
{
	ft_bzero(view, sizeof(t_view));
	view->dirty = 1;
	view->show_fps = 1;
	view->quality = QUALITY_AUTO;
	view->last_tick = now_us();
	view->frame_us = 1;
}

/*
** Builds the "fps: N" text from the duration of the last render. The
** caller frees it. Returns NULL if an allocation fails.
*/
static char	*fps_text(t_window_data *data)
{
	char	*number;

	number = gc_itoa(data->gc, (int)(1000000L / (data->view.frame_us + 1)));
	if (!number)
		return (NULL);
	return (gc_strjoin(data->gc, "fps: ", number));
}


/*
** Writes the fps counter and the quality mode over the image. It has to
** run after mlx_put_image_to_window, which would otherwise cover it.
*/
void	draw_overlay(t_window_data *data)
{
	static char	*quality_names[QUALITY_COUNT] = {"quality: full",
		"quality: auto", "quality: low"};
	char		*text;

	if (!data->view.show_fps || !gc_scope_push(data->gc))
		return ;
	text = fps_text(data);
	if (text)
		mlx_string_put(data->window->mlx, data->window->win, 10, 20,
			OVERLAY_COLOR, text);
	gc_scope_pop(data->gc);
	mlx_string_put(data->window->mlx, data->window->win, 10, 40,
		OVERLAY_COLOR, quality_names[data->view.quality]);
}

