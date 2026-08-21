/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:31:12 by akivam            #+#    #+#             */
/*   Updated: 2026/08/21 21:11:53 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_BONUS_H
# define RENDER_BONUS_H

# include "render.h"
# include "types.h"

typedef struct s_window_data
{
	t_window	*window;
	t_scene		*scene;
}				t_window_data;

#endif