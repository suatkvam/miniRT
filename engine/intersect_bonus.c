/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 19:18:25 by akivam            #+#    #+#             */
/*   Updated: 2026/11/01 01:56:55 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
 
/*
** Wraps intersect_sphere so it matches the common t_intersect_func
** signature, extracting the sphere shape from the generic object.
*/
static t_bool	wrap_sphere(t_ray ray, t_object object, t_hit *hit)
{
	return (intersect_sphere(ray, object.shape.sphere, hit));
}

/*
** Wraps intersect_plane so it matches the common t_intersect_func
** signature, extracting the plane shape from the generic object.
*/
static t_bool	wrap_plane(t_ray ray, t_object object, t_hit *hit)
{
	return (intersect_plane(ray, object.shape.plane, hit));
}

/*
** Wraps intersect_cylinder so it matches the common t_intersect_func
** signature, extracting the cylinder shape from the generic object.
*/
static t_bool	wrap_cylinder(t_ray ray, t_object object, t_hit *hit)
{
	return (intersect_cylinder(ray, object.shape.cylinder, hit));
}

/*
** Returns the correct intersect wrapper for a given object type,
** using the enum value as a direct array index (no switch/case).
** Array order must match t_obj_type: SPHERE, CYLINDER, PLANE.
*/
static t_intersect_func	get_intersect_func(t_obj_type type)
{
	static t_intersect_func	obj_wrap[OBJ_COUNT] = {
		wrap_sphere,
		wrap_cylinder,
		wrap_plane,
		wrap_cone,
		wrap_hyperboloid,
		wrap_paraboloid
	};

	return (obj_wrap[type]);
}

/*
** Tests a ray against every object in the scene and returns the
** nearest valid intersection, if any.
** Returns TRUE and fills 'closest_hit' if at least one object was hit.
*/
t_bool	intersect_scene(t_ray ray, t_scene *scene, t_hit *closest_hit)
{
	int					i;
	t_hit				current_hit;
	t_intersect_func	func;
	t_bool				found;

	i = 0;
	found = FALSE;
		while (i < scene->obj_count)
	{
		func = get_intersect_func(scene->objects[i].type);
		if (func(ray, scene->objects[i], &current_hit))
		{
			if (!found || current_hit.t < closest_hit->t)
			{
				if (scene->objects[i].checker)
					current_hit.color = checker_color(current_hit.point,
							current_hit.color,
							scene->objects[i].checker_color);
				*closest_hit = current_hit;
				found = TRUE;
			}
		}
		i++;
	}
	return (found);
}
