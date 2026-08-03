/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 20:06:39 by akivam            #+#    #+#             */
/*   Updated: 2026/08/03 21:56:31 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mlx/mlx.h"
#include "render.h"

/*
** Initializes MLX: opens a connection, creates a window, and creates
** an off-screen image buffer for fast pixel writes (blit rendering).
** The image's raw pixel buffer address is stored for direct access.
*/
t_window	init_window(void)
{
	t_window	window;

	window.mlx = mlx_init();
	window.win = mlx_new_window(window.mlx, WIDTH, HEIGHT, "miniRT");
	window.img = mlx_new_image(window.mlx, WIDTH, HEIGHT);
	window.addr = mlx_get_data_addr(window.img, &window.bit_per_px,
			&window.line_length, &window.endian);
	return (window);
}

/*
** Packs an RGB color into a single 24-bit integer, matching the
** pixel format expected by MLX (0xRRGGBB): red in bits 16-23,
** green in bits 8-15, blue in bits 0-7.
*/
static	int color_to_int(t_color color)
{
	return ((color.r << 16) | (color.g << 8) | color.b);
}

/*
** Writes a single pixel directly into the image buffer at (x, y).
** Bounds-checked against WIDTH/HEIGHT; out-of-range coordinates
** are silently ignored.
*/
void	put_pixel(t_window *window, int x, int y, t_color color)
{
	char	*dest;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dest = window->addr + (y * window->line_length + x * (window->bit_per_px
				/ 8));
	*(unsigned int *)dest = color_to_int(color);
}
