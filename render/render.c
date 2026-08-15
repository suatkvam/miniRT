/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 20:06:39 by akivam            #+#    #+#             */
/*   Updated: 2026/08/15 19:53:53 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../mlx/mlx.h"
#include "render.h"
#include "libft.h"

/*
** Initializes MLX: opens a connection, creates a window, and creates
** an off-screen image buffer for fast pixel writes (blit rendering).
** The image's raw pixel buffer address is stored for direct access.
*/
t_window	init_window(void)
{
	t_window	window;

	window.mlx = mlx_init();
	if (!window.mlx)
	{
		ft_err_printf("Error\nmlx_init failed\n");
		exit(1);
	}
	window.win = mlx_new_window(window.mlx, WIDTH, HEIGHT, "miniRT");
	if (!window.win)
	{
		ft_err_printf("Error\nmlx_new_window failed\n");
		exit(1);
	}
	window.img = mlx_new_image(window.mlx, WIDTH, HEIGHT);
	if (!window.img)
	{
		ft_err_printf("Error\nmlx_new_image failed\n");
		exit(1);
	}
	window.addr = mlx_get_data_addr(window.img, &window.bit_per_px,
			&window.line_length, &window.endian);
	return (window);
}

/*
** Packs an RGB color into a single 24-bit integer, matching the
** pixel format expected by MLX (0xRRGGBB): red in bits 16-23,
** green in bits 8-15, blue in bits 0-7.
*/
static int	color_to_int(t_color color)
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

/*
** Renders a single pixel: casts a ray through it, finds the nearest
** scene intersection (if any), computes lighting, and writes the
** resulting color into the image buffer. Unhit pixels render black.
*/
static void	render_pixel(t_window *window, t_scene *scene,
		t_camera_vectors cam_vec, t_pixel pixel)
{
	t_ray	ray;
	t_hit	hit;
	t_color	color;

	ray = generate_ray(pixel.x, pixel.y, scene->camera, cam_vec);
	if (intersect_scene(ray, scene, &hit) == TRUE)
		color = calc_lighting(hit, scene);
	else
		color = (t_color){0, 0, 0};
	put_pixel(window, pixel.x, pixel.y, color);
}

/*
** Renders the full scene by iterating over every pixel (WIDTH x
** HEIGHT), computing camera basis vectors once beforehand since
** they don't change per pixel.
*/
void	render_scene(t_window *window, t_scene *scene)
{
	t_camera_vectors	cam_vec;
	t_pixel				pixel;

	cam_vec = get_camera_vec(scene->camera.dir);
	pixel.y = 0;
	while (pixel.y < HEIGHT)
	{
		pixel.x = 0;
		while (pixel.x < WIDTH)
		{
			render_pixel(window, scene, cam_vec, pixel);
			pixel.x++;
		}
		pixel.y++;
	}
}
