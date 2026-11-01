/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 04:58:49 by harici            #+#    #+#             */
/*   Updated: 2026/11/01 19:39:53 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "render.h"
#include "events.h"
#include "parser.h"
#include "math3d.h"
#include "types.h"
#include "mlx.h"

int	main(int argc, char *argv[])
{
	t_scene		scene;
	t_window	window;
 
	if (!validate_input(argc, argv))
		return (1);
	if (!parse_scene_file(argv[1], &scene))
		return (1);
	window = init_window();
	setup_hooks(&window);
	render_scene(&window, &scene);
	mlx_put_image_to_window(window.mlx, window.win, window.img, 0, 0);
	mlx_loop(window.mlx);
	destroy_window(&window);
	return (0);
}

