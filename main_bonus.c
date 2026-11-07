/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 21:18:27 by akivam            #+#    #+#             */
/*   Updated: 2026/11/07 21:09:02 by akivam           ###   ########.fr       */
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

int	main(int argc, char *argv[])
{
	t_scene			scene;
	t_window		window;
	t_window_data	data;
 
	if (!validate_input(argc, argv))
		return (1);
	if (!parse_scene_file(argv[1], &scene))
		return (1);
	window = init_window();
	set_overlay_font(&window);
	data.window = &window;
	data.scene = &scene;
	data.gc = gc_create();
	if (!data.gc)
		return (1);
	init_view(&data.view);
	setup_hooks_bonus(&data);
	mlx_loop(window.mlx);
	destroy_window(&window);
	gc_destroy(data.gc);
	return (0);
}

