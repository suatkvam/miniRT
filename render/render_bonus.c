/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 20:46:49 by akivam            #+#    #+#             */
/*   Updated: 2026/11/06 21:33:47 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render_bonus.h"

/*
** Casts a ray through one pixel and returns its final color: lit if it
** hits something, black otherwise.
*/
static t_color	trace_pixel(t_scene *scene, t_camera_vectors camera_vector,
		t_pixel pixel)
{
	t_ray	ray;
	t_hit	hit;

	ray = generate_ray(pixel.x, pixel.y, scene->camera, camera_vector);
	if (intersect_scene(ray, scene, &hit) == TRUE)
		return (calc_lighting(hit, scene));
	return ((t_color){0, 0, 0});
}

/*
** Paints a step x step block whose top-left corner is origin. put_pixel
** ignores coordinates outside the image, so blocks at the edge are safe.
*/
static void	fill_block(t_window *window, t_pixel origin, int step,
		t_color color)
{
	int	dx;
	int	dy;

	dy = 0;
	while (dy < step)
	{
		dx = 0;
		while (dx < step)
		{
			put_pixel(window, origin.x + dx, origin.y + dy, color);
			dx++;
		}
		dy++;
	}
}

/*
** Draws one row of blocks: one ray per block, taken at its top-left
** pixel, and the result fills the whole block.
*/
static void	render_row(t_render_job *job, int y)
{
	t_pixel	pixel;

	pixel.y = y;
	pixel.x = 0;
	while (pixel.x < WIDTH)
	{
		fill_block(job->window, pixel, job->step, trace_pixel(job->scene,
				job->camera_vector, pixel));
		pixel.x += job->step;
	}
}

/*
** Draws every block row that belongs to the job. With first_row = i and
** row_stride = n, job i takes rows i, i + n, i + 2n... so the work is
** spread over the whole screen and every job gets a similar load.
*/

static void	render_rows(t_render_job *job)
{
	int	y;

	y = job->first_row * job->step;
	while (y < HEIGHT)
	{
		render_row(job, y);
		y += job-> row_stride * job->step;
	}
}

/*
** Renders a whole frame into the image buffer with the given block size
** (1 = every pixel, 2 = a quarter of the rays). The image is not shown
** here; the caller puts it on the window.
*/
void	render_frame(t_window_data *data, int step)
{
	t_render_job	job;

	job.window = data->window;
	job.scene = data->scene;
	job.camera_vector = get_camera_vec(data->scene->camera.dir);
	job.step = step;
	job.first_row = 0;
	job.row_stride = 1;
	render_rows(&job);
}
