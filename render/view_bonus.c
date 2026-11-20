/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   view_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 21:36:31 by akivam            #+#    #+#             */
/*   Updated: 2026/11/19 19:15:35 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_settings_bonus.h"
#include "garbage_collector.h"
#include "libft.h"
#include "mlx.h"
#include "render_bonus.h"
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
	view->threads = sysconf(_SC_NPROCESSORS_ONLN);
	if (view->threads > MAX_THREAD)
		view->threads = MAX_THREAD;
	if (view->threads < 1)
		view->threads = 1;
	view->full_us = 100000;
	view->average_us = 100000;
}

/*
** Builds the "fps: N" text from the duration of the last render. The
** caller frees it. Returns NULL if an allocation fails.
*/
char	*label_number(t_window_data *data, char *label, int number)
{
	char	*text;

	text = gc_itoa(data->gc, number);
	if (!text)
		return (NULL);
	return (gc_strjoin(data->gc, label, text));
}

/*
** Writes one line of overlay text at the given line number (20 pixels
** apart). A NULL text is skipped, so a failed allocation draws nothing.
*/
void	draw_text(t_window_data *data, int line, char *text)
{
	if (!text)
		return ;
	mlx_string_put(data->window->mlx, data->window->win, OVERLAY_X + 1,
		OVERLAY_LINE_HEIGHT * line + 1, 0x000000, text);
	mlx_string_put(data->window->mlx, data->window->win, OVERLAY_X,
		OVERLAY_LINE_HEIGHT * line, OVERLAY_COLOR, text);
}

/*
** Writes the fps counter, the quality mode and the key help over the
** image. It has to run after mlx_put_image_to_window, which would
** otherwise cover it.
*/
void	draw_overlay(t_window_data *data)
{
	static char	*quality_names[QUALITY_COUNT] = {"quality: full",
		"quality: auto", "quality: low"};

	if (!data->view.show_fps || !gc_scope_push(data->gc))
		return ;
	draw_text(data, 1, label_number(data, "fps: ",
			(int)(1000000L / (data->view.average_us + 1))));
	draw_text(data, 2, quality_names[data->view.quality]);
	draw_text(data, 3, label_number(data, "threads: ", data->view.threads));
	draw_text(data, 4, selection_text(data));
	draw_help(data);
	gc_scope_pop(data->gc);
}
