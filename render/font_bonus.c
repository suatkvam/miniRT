/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   font_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 21:01:47 by akivam            #+#    #+#             */
/*   Updated: 2026/11/10 20:30:33 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render_bonus.h"
#include "engine_settings_bonus.h"
#include "mlx_int.h"

/*
** Gives the window's graphics context a larger X11 font, so that
** mlx_string_put draws bigger text. MLX has no API for this, so the
** display and the context are read from its internal structures. If the
** font is not installed the default one stays, nothing breaks.
*/

void	set_overlay_font(t_window *window)
{
	t_xvar		*xvar;
	t_win_list	*win;
	XFontStruct	*font;

	xvar = (t_xvar *)window->mlx;
	win = (t_win_list *)window->win;
	font = XLoadQueryFont(xvar->display, OVERLAY_FONT);
	if (!font)
		return ;
	XSetFont(xvar->display, win->gc, font->fid);
	XFreeFont(xvar->display, font);
}
