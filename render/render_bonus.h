/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:31:12 by akivam            #+#    #+#             */
/*   Updated: 2026/11/16 19:35:06 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_BONUS_H
# define RENDER_BONUS_H

# include "render.h"
# include "types.h"
# include "garbage_collector.h"

/*Bits of t_view.keys: which movement keys are held down*/
# define KEY_FLAG_FORWARD 1
# define KEY_FLAG_BACK 2
# define KEY_FLAG_LEFT 4
# define KEY_FLAG_RIGHT 8
# define HELP_LINES 6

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
	int		keys;
	int		dirty;
	int		show_fps;
	int		show_help;
	int		quality;
	int		threads;
	int		mouse_down;
	int		mouse_x;
	int		mouse_y;
	int		turn_x;
	int		turn_y;
	int		mouse_look;
	int		turning;
	long	last_tick;
	long	frame_us;
	long	full_us;
	long	average_us;
}			t_view;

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

/*thread_bonus*/
void					render_threads(t_window_data *data, int step);
void					cycle_threads(t_view *view);

/*view_bonuys*/
long					now_us(void);
void					init_view(t_view *view);
void					draw_text(t_window_data *data, int line, char *text);
void					draw_overlay(t_window_data *data);

/*help_bonus*/
void					draw_help(t_window_data *data);

/*font_bonus*/
void					set_overlay_font(t_window *window);
#endif