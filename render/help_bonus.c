/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 20:36:16 by akivam            #+#    #+#             */
/*   Updated: 2026/11/19 19:16:17 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render_bonus.h"

/*
** Draws the key help under the fps, quality and threads lines (the first
** three overlay lines). Closed, it is a single hint line; open (H), one
** line per key. Add a line here and raise HELP_LINES when a new key is
** added.
*/

void	draw_help(t_window_data *data)
{
	static char	*help_lines[HELP_LINES] = {"W A S D / arrows: move",
		"M: mouse look", "TAB: select object or light",
		"J L I K U O: move selected", "Q: quality mode", "T: threads",
		"F: hide overlay", "H: hide keys", "ESC: quit"};
	int			i;

	if (!data->view.show_help)
	{
		draw_text(data, 5, "H: show keys");
		return ;
	}
	i = 0;
	while (i < HELP_LINES)
	{
		draw_text(data, 5 + i, help_lines[i]);
		i++;
	}
}
