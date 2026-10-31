/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 21:18:27 by akivam           #+#    #+#             */
/*   Updated: 2026/08/21 21:18:27 by akivam           ###   ########.fr       */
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

static void	fill_scene(t_scene *scene)
{
	scene->ambient.ratio = 0.1f;
	scene->ambient.color = (t_color){255, 255, 255};
	scene->camera.pos = (t_3D_vec){0.0f, 0.0f, -5.0f};
	scene->camera.dir = vec3_normalize((t_3D_vec){0.0f, 0.0f, 1.0f});
	scene->camera.fov = 70.0f;
	scene->light_count = 2;
	scene->light[0].pos = (t_3D_vec){-5.0f, 5.0f, -5.0f};
	scene->light[0].brightness = 0.7f;
	scene->light[0].color = (t_color){255, 0, 0};
	scene->light[1].pos = (t_3D_vec){5.0f, 5.0f, -5.0f};
	scene->light[1].brightness = 0.7f;
	scene->light[1].color = (t_color){0, 0, 255};
	scene->objects[1].checker = 1;
	scene->objects[1].checker_color = (t_color){255, 255, 255};
	scene->obj_count = 3;
	scene->objects[0].type = OBJ_SPHERE;
	scene->objects[0].shape.sphere.center = (t_3D_vec){0.0f, 0.0f, 0.0f};
	scene->objects[0].shape.sphere.diameter = 2.0f;
	scene->objects[0].shape.sphere.color = (t_color){255, 255, 255};
	scene->objects[1].type = OBJ_PLANE;
	scene->objects[1].shape.plane.point = (t_3D_vec){0.0f, -2.0f, 0.0f};
	scene->objects[1].shape.plane.normal = (t_3D_vec){0.0f, 1.0f, 0.0f};
	scene->objects[1].shape.plane.color = (t_color){0, 255, 0};
	scene->objects[2].type = OBJ_CYLINDER;
	scene->objects[2].shape.cylinder.center = (t_3D_vec){2.0f, 0.0f, 2.0f};
	scene->objects[2].shape.cylinder.axis = (t_3D_vec){0.0f, 1.0f, 0.0f};
	scene->objects[2].shape.cylinder.diameter = 1.0f;
	scene->objects[2].shape.cylinder.height = 3.0f;
	scene->objects[2].shape.cylinder.color = (t_color){0, 0, 255};
}

int	main(int argc, char *argv[])
{
	t_scene			scene;
	t_window		window;
	t_window_data	data;

	if (!validate_input(argc, argv))
		return (1);
	fill_scene(&scene);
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