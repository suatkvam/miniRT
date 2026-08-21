/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 20:55:03 by harici            #+#    #+#             */
/*   Updated: 2026/08/21 21:10:07 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENTS_BONUS_H
# define EVENTS_BONUS_H

# include "../mlx/mlx.h"
# include "render_bonus.h"

/*X11 keysym*/
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_UP 65362
# define KEY_RIGHT 65363
# define KEY_DOWN 65364

/*X11 event codes and masks used by mlx_hook*/
# define KEY_PRESS 2
# define KEY_PRESS_MASK 1
# define DESTROY_NOTIFY 17
# define DEFAULT_MASK 0

void	setup_hooks_bonus(t_window_data *data);

#endif
