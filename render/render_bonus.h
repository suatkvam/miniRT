/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:31:12 by akivam            #+#    #+#             */
/*   Updated: 2026/11/06 22:03:19 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_BONUS_H
# define RENDER_BONUS_H

# include "render.h"
# include "types.h"

/*Bits of t_view.keys: which movement keys are held down*/
# define KEY_FLAG_FORWARD 1
# define KEY_FLAG_BACK 2
# define KEY_FLAG_LEFT 4
# define KEY_FLAG_RIGHT 8

/*Render quality modes, cycled with Q*/
typedef enum quality
{
	QUALITY_FULL,
	QUALITY_AUTO,
	QUALITY_LOW,
	QUALITY_COUNT,
}						t_quality;

/*
** Everything the loop hook needs between two frames: which keys are held,
** whether a redraw is due, the overlay and quality settings, and timing.
*/
typedef struct s_view
{
	int					keys;
	int					dirty;
	int					show_fps;
	int					quality;
	long				last_tick;
	long				frame_us;
}	t_view;

# include "garbage_collector.h"

typedef struct s_window_data
{
	t_window		*window;
	t_scene			*scene;
	t_gc_context	*gc;
	t_view			view;
}					t_window_data;

/*
** One slice of a frame: the block rows first_row, first_row + row_stride,
** first_row + 2 * row_stride, ... A block is step x step pixels. A single
** job with stride 1 draws the whole frame; later one job per thread.
*/
typedef struct s_render_job
{
	t_window			*window;
	t_scene				*scene;
	t_camera_vectors	camera_vector;
	int					step;
	int					first_row;
	int					row_stride;
}						t_render_job;

/*render_bonus*/
void					render_rows(t_render_job *job);
void					render_frame(t_window_data *data, int step);

/*view_bonuys*/
long					now_us(void);
void					init_view(t_window_data *data);

#endif