/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 21:18:27 by akivam            #+#    #+#             */
/*   Updated: 2026/11/02 17:38:45 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "engine_bonus.h"
#include "render.h"
#include "render_bonus.h"
#include "events_bonus.h"
#include "parser.h"
#include "math3d.h"
#include "types.h"
#include "mlx.h"
#include "libft.h"
#include <stdio.h>
int	main(int argc, char *argv[])
{
	t_scene			scene;
	t_window		window;
	t_window_data	data;

	if (!validate_input(argc, argv))
		return (1);
	if (!parse_scene_file(argv[1], &scene))
		return (1);
	scene.objects[0].bump = 1.0f;
	printf("objs=%d type=%d bump=%.2f\n", scene.obj_count,
	scene.objects[0].type, scene.objects[0].bump);
	window = init_window();
	data.window = &window;
	data.scene = &scene;
	setup_hooks_bonus(&data);
	render_scene(&window, &scene);
	mlx_put_image_to_window(window.mlx, window.win, window.img, 0, 0);
	mlx_loop(window.mlx);
	destroy_window(&window);
	return (0);
}
