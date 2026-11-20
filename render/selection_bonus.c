/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:07:33 by akivam            #+#    #+#             */
/*   Updated: 2026/11/20 22:08:26 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render_bonus.h"

/*
** Overlay line that says what the movement keys move now: "selected:
** sphere 2" for the second object, "selected: light 1" for the first
** light. The text comes from the gc, the caller draws it inside a scope.
*/

char	*selection_text(t_window_data *data)
{
	static char	*names[OBJ_COUNT] = {"selected: sphere ",
		"selected: cylinder ", "selected: plane ", "selected: cone ",
		"selected: hyperboloid ", "selected: paraboloid "};
	int			selected;
 
	selected = data->view.selected;
	if (selected <= 0)
		return ("selected: none (TAB)");
	if (selected <= data->scene->obj_count)
		return (label_number(data,
				names[data->scene->objects[selected - 1].type], selected));
	return (label_number(data, "selected: light ",
			selected - data->scene->obj_count));
}
