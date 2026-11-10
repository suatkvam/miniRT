/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:52:25 by akivam            #+#    #+#             */
/*   Updated: 2026/11/10 20:28:01 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_settings_bonus.h"
#include "render_bonus.h"
#include <pthread.h>

/*
** Entry point of one render thread: it draws its share of the block rows.
** The scene and the camera are only read, and every thread writes other
** rows of the image, so no lock is needed.
*/
static void	*thread_main(void *arg)
{
	render_rows((t_render_job *)arg);
	return (NULL);
}

/*
** Fills the job with index i of data->view.threads: it takes the block
** rows i, i + n, i + 2n... of the frame.
*/
static void	init_job(t_render_job *job, t_window_data *data, int step,
		int index)
{
	job->window = data->window;
	job->scene = data->scene;
	job->camera_vector = get_camera_vec(data->scene->camera.dir);
	job->step = step;
	job->first_row = index;
	job->row_stride = data->view.threads;
}

/*
** Waits for every thread that was really started.
*/
static void	join_threads(pthread_t *threads, int *started, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (started[i])
			pthread_join(threads[i], NULL);
		i++;
	}
}

/*
** Renders a whole frame with data->view.threads threads and returns when
** all of them are done, so the scene cannot change while a frame is being
** drawn. If a thread cannot be created, its rows are drawn right here
** instead, so the frame is always complete.
*/
void	render_threads(t_window_data *data, int step)
{
	t_render_job	jobs[MAX_THREAD];
	pthread_t		threads[MAX_THREAD];
	int				started[MAX_THREAD];
	int				count;
	int				i;

	count = data->view.threads;
	i = 0;
	while (i < count)
	{
		init_job(&jobs[i], data, step, i);
		started[i] = pthread_create(&threads[i], NULL, thread_main,
				&jobs[i]) == 0;
		if (!started[i])
			render_rows(&jobs[i]);
		i++;
	}
	join_threads(threads, started, count);
}

/*
** Steps the thread count through THREAD_OPTIONS values (1, 2, 4, 8, 12).
** An unknown count restarts from 1.
*/
void	cycle_threads(t_view *view)
{
	static const int	options[THREAD_OPTIONS] = {1, 2, 4, 8, 12};
	int					i;

	i = 0;
	while (i < THREAD_OPTIONS - 1 && options[i] != view->threads)
		i++;
	view->threads = options[(i + 1) % THREAD_OPTIONS];
}
