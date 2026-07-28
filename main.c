/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 04:58:49 by harici            #+#    #+#             */
/*   Updated: 2026/07/28 19:20:57 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "math3d.h"
#include <stdio.h>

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
		scene->ambient.color.r, scene->ambient.color.g,
		scene->ambient.color.b);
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

int	main(void)
{
	t_scene	scene;

	// test_vector_math();
	fill_scene(&scene);
	print_scene(&scene);
	return (0);
}
