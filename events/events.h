/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 00:52:15 by harici            #+#    #+#             */
/*   Updated: 2026/08/15 23:14:30 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENTS_H
# define EVENTS_H

# include "render.h"

/*X11 keysym*/
# define KEY_ESC 65307

/*X11 event codes and masks used by mlx_hook*/
# define KEY_PRESS 2
# define KEY_PRESS_MASK 1
# define DESTROY_NOTIFY 17
# define DEFAULT_MASK 0
# define EXPOSE 12
# define EXPOSE_MASK 32768

void	setup_hooks(t_window *window);

#endif
