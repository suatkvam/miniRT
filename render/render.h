/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 20:46:13 by akivam            #+#    #+#             */
/*   Updated: 2026/08/15 18:52:23 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "engine.h"

typedef struct s_window
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bit_per_px;
	int		line_length;
	int		endian;
}			t_window;

typedef struct s_pixel
{
	int		x;
	int		y;
}			t_pixel;

t_window	init_window(void);

void		put_pixel(t_window *window, int x, int y, t_color color);

/*render loop*/
void		render_scene(t_window *window, t_scene *scene);

/*close and free MLX resources*/
void		destroy_window(t_window *window);

#endif