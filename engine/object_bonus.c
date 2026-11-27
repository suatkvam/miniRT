/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   object_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:18:19 by akivam            #+#    #+#             */
/*   Updated: 2026/11/27 21:19:45 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "engine_bonus.h"
#include <stdlib.h>

/*
** Address of the position of the selected item: 0 is nothing, 1 to
** obj_count are the objects, the numbers after that are the lights.
** Every shape struct (sphere, plane, cylinder, cone, hyperboloid,
** paraboloid) starts with its position vector (center, point, apex or
** vertex), so the address of the shape union is the address of that
** vector for every type. Keep the position as the first field of the shape
** structs, or this breaks without a compiler error.
*/
static t_3D_vec	*selected_position(t_scene *scene, int selected)
{
	if (selected <= 0)
		return (NULL);
	if (selected <= scene->obj_count)
		return ((t_3D_vec *)&scene->objects[selected - 1].shape);
	if (selected <= scene->obj_count + scene->light_count)
		return (&scene->light[selected - 1 - scene->obj_count].pos);
	return (NULL);
}

/*
** Moves the selected object or light by delta. Nothing selected: nothing
** happens.
*/
void	move_selected(t_scene *scene, int selected, t_3D_vec delta)
{
	t_3D_vec	*position;

	position = selected_position(scene, selected);
	if (position)
		*position = vec3_add(*position, delta);
}

/*
** The selection that follows `selected`: none, every object, every light,
** then none again.
*/
int	next_selection(t_scene *scene, int selected)
{
	return ((selected + 1) % (scene->obj_count + scene->light_count + 1));
}
