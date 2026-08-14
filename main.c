/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 04:58:49 by harici            #+#    #+#             */
/*   Updated: 2026/08/15 01:11:21 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine.h"
#include "render.h"
#include "events.h"
#include "parser.h"
#include "math3d.h"
#include "types.h"
#include <stdio.h>
#include "mlx.h"

static void	print_vec(const char *label, t_3D_vec v)
{
	printf("  %s = (%.3f, %.3f, %.3f)\n", label, v.x, v.y, v.z);
}

// static void	test_vector_math(void)
// {
// 	t_3D_vec	a;
// 	t_3D_vec	b;

// 	a = (t_3D_vec){1.0f, 2.0f, 3.0f};
// 	b = (t_3D_vec){4.0f, -1.0f, 2.0f};
// 	printf("--- vector math test ---\n");
// 	print_vec("a", a);
// 	print_vec("b", b);
// 	print_vec("a + b", vec3_add(a, b));
// 	print_vec("a - b", vec3_sub(a, b));
// 	print_vec("a * 2", vec3_mul(a, 2.0f));
// 	print_vec("a / 2", vec3_div(a, 2.0f));
// 	print_vec("-a", vec3_negate(a));
// 	print_vec("a x b", vec3_cross(a, b));
// 	printf("  a . b = %.3f\n", vec3_dot(a, b));
// 	printf("  |a| = %.3f\n", vec3_length(a));
// 	print_vec("normalize(a)", vec3_normalize(a));
// }

static void	fill_scene(t_scene *scene)
{
	scene->ambient.ratio = 0.2f;
	scene->ambient.color = (t_color){255, 255, 255};
	scene->camera.pos = (t_3D_vec){0.0f, 0.0f, -5.0f};
	scene->camera.dir = vec3_normalize((t_3D_vec){0.0f, 0.0f, 1.0f});
	scene->camera.fov = 70.0f;
	scene->light_count = 1;
	scene->light[0].pos = (t_3D_vec){5.0f, 5.0f, -5.0f};
	scene->light[0].brightness = 0.8f;
	scene->light[0].color = (t_color){255, 255, 255};
	scene->obj_count = 3;
	scene->objects[0].type = OBJ_SPHERE;
	scene->objects[0].shape.sphere.center = (t_3D_vec){0.0f, 0.0f, 0.0f};
	scene->objects[0].shape.sphere.diameter = 2.0f;
	scene->objects[0].shape.sphere.color = (t_color){255, 0, 0};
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

static void	print_object(t_object *obj)
{
	if (obj->type == OBJ_SPHERE)
	{
		printf("  SPHERE diameter=%.2f color=(%d,%d,%d)\n",
			obj->shape.sphere.diameter, obj->shape.sphere.color.r,
			obj->shape.sphere.color.g, obj->shape.sphere.color.b);
		print_vec("    center", obj->shape.sphere.center);
	}
	else if (obj->type == OBJ_PLANE)
	{
		printf("  PLANE color=(%d,%d,%d)\n", obj->shape.plane.color.r,
			obj->shape.plane.color.g, obj->shape.plane.color.b);
		print_vec("    point", obj->shape.plane.point);
		print_vec("    normal", obj->shape.plane.normal);
	}
	else if (obj->type == OBJ_CYLINDER)
	{
		printf("  CYLINDER diameter=%.2f height=%.2f color=(%d,%d,%d)\n",
			obj->shape.cylinder.diameter, obj->shape.cylinder.height,
			obj->shape.cylinder.color.r, obj->shape.cylinder.color.g,
			obj->shape.cylinder.color.b);
		print_vec("    center", obj->shape.cylinder.center);
		print_vec("    axis", obj->shape.cylinder.axis);
	}
}

static void	print_scene(t_scene *scene)
{
	int	i;

	printf("--- scene ---\n");
	printf("ambient: ratio=%.2f color=(%d,%d,%d)\n", scene->ambient.ratio,
		scene->ambient.color.r, scene->ambient.color.g, scene->ambient.color.b);
	printf("camera: fov=%.1f\n", scene->camera.fov);
	print_vec("  pos", scene->camera.pos);
	print_vec("  dir", scene->camera.dir);
	printf("lights (%d):\n", scene->light_count);
	i = 0;
	while (i < scene->light_count)
	{
		printf("  light[%d]: brightness=%.2f color=(%d,%d,%d)\n", i,
			scene->light[i].brightness, scene->light[i].color.r,
			scene->light[i].color.g, scene->light[i].color.b);
		print_vec("    pos", scene->light[i].pos);
		i++;
	}
	printf("objects (%d):\n", scene->obj_count);
	i = 0;
	while (i < scene->obj_count)
	{
		print_object(&scene->objects[i]);
		i++;
	}
}

static void	test_generate_ray(t_scene *scene)
{
	t_camera_vectors	cam_vec;
	t_ray				ray;

	cam_vec = get_camera_vec(scene->camera.dir);
	printf("--- generate_ray test ---\n");
	ray = generate_ray(0, 0, scene->camera, cam_vec);
	printf("pixel (0, 0) - top-left:\n");
	print_vec("  origin", ray.origin);
	print_vec("  dir", ray.dir);
	ray = generate_ray(WIDTH / 2, HEIGHT / 2, scene->camera, cam_vec);
	printf("pixel (%d, %d) - center:\n", WIDTH / 2, HEIGHT / 2);
	print_vec("  origin", ray.origin);
	print_vec("  dir", ray.dir);
	ray = generate_ray(WIDTH - 1, HEIGHT - 1, scene->camera, cam_vec);
	printf("pixel (%d, %d) - bottom-right:\n", WIDTH - 1, HEIGHT - 1);
	print_vec("  origin", ray.origin);
	print_vec("  dir", ray.dir);
}

static void	test_intersections(t_scene *scene)
{
	t_ray	ray;
	t_hit	hit;

	printf("--- intersection tests ---\n");
	ray = init_ray((t_3D_vec){0, 0, -5}, (t_3D_vec){0, 0, 1});
	if (intersect_sphere(ray, scene->objects[0].shape.sphere, &hit))
	{
		printf("sphere hit: t=%.3f\n", hit.t);
		print_vec("  point", hit.point);
		print_vec("  normal", hit.normal);
	}
	else
		printf("sphere: no hit (unexpected!)\n");
	ray = init_ray((t_3D_vec){0, 5, -5}, (t_3D_vec){0, -1, 0});
	if (intersect_plane(ray, scene->objects[1].shape.plane, &hit))
	{
		printf("plane hit: t=%.3f\n", hit.t);
		print_vec("  point", hit.point);
	}
	else
		printf("plane: no hit (unexpected!)\n");
	ray = init_ray((t_3D_vec){2, 0, -5}, (t_3D_vec){0, 0, 1});
	if (intersect_cylinder(ray, scene->objects[2].shape.cylinder, &hit))
	{
		printf("cylinder hit: t=%.3f\n", hit.t);
		print_vec("  point", hit.point);
		print_vec("  normal", hit.normal);
	}
	else
		printf("cylinder: no hit (unexpected!)\n");
	ray = init_ray((t_3D_vec){2, 10, -5}, (t_3D_vec){0, 0, 1});
	if (intersect_cylinder(ray, scene->objects[2].shape.cylinder, &hit))
		printf("cylinder (too high): hit at t=%.3f (unexpected!)\n", hit.t);
	else
		printf("cylinder (too high): no hit (expected)\n");
	ray = init_ray((t_3D_vec){2, 10, 2}, (t_3D_vec){0, -1, 0});
	if (intersect_cylinder(ray, scene->objects[2].shape.cylinder, &hit))
	{
		printf("cylinder top cap hit: t=%.3f\n", hit.t);
		print_vec("  point", hit.point);
		print_vec("  normal", hit.normal);
	}
	else
		printf("cylinder top cap: no hit (unexpected!)\n");
}

static void	test_intersect_scene(t_scene *scene)
{
	t_ray	ray;
	t_hit	hit;

	printf("--- intersect_scene test ---\n");

	ray = init_ray((t_3D_vec){0, 0, -5}, (t_3D_vec){0, 0, 1});
	if (intersect_scene(ray, scene, &hit))
	{
		printf("scene hit: t=%.3f\n", hit.t);
		print_vec("  point", hit.point);
	}
	else
		printf("scene: no hit (unexpected!)\n");

	ray = init_ray((t_3D_vec){0, 0, -5}, (t_3D_vec){0, 0, -1});
	if (intersect_scene(ray, scene, &hit))
		printf("scene hit (unexpected! should be no hit)\n");
	else
		printf("scene: correctly no hit\n");
}

static void	test_lighting(t_scene *scene)
{
	t_ray	ray;
	t_hit	hit;
	t_color	color;

	printf("--- lighting test ---\n");
	ray = init_ray((t_3D_vec){0, 0, -5}, (t_3D_vec){0, 0, 1});
	if (intersect_scene(ray, scene, &hit))
	{
		color = calc_lighting(hit, scene);
		printf("sphere lit color: (%d, %d, %d)\n", color.r, color.g, color.b);
	}
	else
		printf("no hit (unexpected!)\n");
}

static void	test_shadow(t_scene *scene)
{
	t_ray	ray;
	t_hit	hit;
	t_color	color;

	printf("--- shadow test ---\n");

	// Sphere hit point, lit normally (baseline, no obstruction)
	ray = init_ray((t_3D_vec){0, 0, -5}, (t_3D_vec){0, 0, 1});
	intersect_scene(ray, scene, &hit);
	color = calc_lighting(hit, scene);
	printf("sphere (no shadow): (%d, %d, %d)\n", color.r, color.g, color.b);

	// Manually check is_in_shadow for the same hit and the scene's light
	if (is_in_shadow(hit, scene->light[0], scene))
		printf("is_in_shadow: TRUE (unexpected!)\n");
	else
		printf("is_in_shadow: FALSE (expected, nothing blocks the light)\n");
}

static void	test_shadow_blocked(t_scene *scene)
{
	t_ray	ray;
	t_hit	hit;
	t_color	color;
	int		saved_count;

	printf("--- shadow blocked test ---\n");
	ray = init_ray((t_3D_vec){0, 0, -5}, (t_3D_vec){0, 0, 1});
	intersect_scene(ray, scene, &hit);

	// Temporarily add a blocking sphere between the hit point and light[0]
	saved_count = scene->obj_count;
	scene->objects[scene->obj_count].type = OBJ_SPHERE;
	scene->objects[scene->obj_count].shape.sphere.center = (t_3D_vec){1, 1, -2};
	scene->objects[scene->obj_count].shape.sphere.diameter = 3.0f;
	scene->objects[scene->obj_count].shape.sphere.color = (t_color){0, 0, 0};
	scene->obj_count++;

	if (is_in_shadow(hit, scene->light[0], scene))
		printf("is_in_shadow: TRUE (expected, blocker is in the way)\n");
	else
		printf("is_in_shadow: FALSE (unexpected!)\n");

	color = calc_lighting(hit, scene);
	printf("sphere (blocked): (%d, %d, %d) - should be ambient only (51,0,0)\n",
		color.r, color.g, color.b);

	scene->obj_count = saved_count;   // restore original scene
}

/*
** TODO (akivam): once render/window.c defines destroy_window(), call it
** right after mlx_loop() returns and declare it in render.h:
**
**     mlx_loop(window.mlx);
**     destroy_window(&window);
**
** ESC and the close button already end the loop via events/events.c, so
** mlx_loop() does return - but nothing frees the MLX resources yet.
** Measured with ASan: 1456 bytes leak in 5 allocations without it,
** including the 136-byte block mlx_init() allocates.
*/
int	main(int argc, char **argv)
{
	t_scene		scene;
	t_window	window;

	if (!validate_input(argc, argv))
		return (1);
	fill_scene(&scene);
	print_scene(&scene);
	test_generate_ray(&scene);
	test_intersections(&scene);
	test_intersect_scene(&scene);
	test_lighting(&scene);
	test_shadow(&scene);
	test_shadow_blocked(&scene);

	window = init_window();
	setup_hooks(&window);
	render_scene(&window, &scene);
	mlx_put_image_to_window(window.mlx, window.win, window.img, 0, 0);
	mlx_loop(window.mlx);
	return (0);
}
