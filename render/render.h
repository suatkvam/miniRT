/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 20:46:13 by akivam            #+#    #+#             */
/*   Updated: 2026/08/03 21:56:56 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

#include "engine.h"
#include "engine.h"

typedef struct s_window
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bit_per_px;
	int		line_length;
	int		endian;
}	t_window;

t_window init_window(void);

void	put_pixel(t_window *window, int x, int y, t_color color);

#endif