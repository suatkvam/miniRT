/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 20:55:03 by harici            #+#    #+#             */
/*   Updated: 2026/11/16 19:35:26 by akivam           ###   ########.fr       */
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
# define KEY_Q 113
# define KEY_F 102
# define KEY_LEFT 65361
# define KEY_UP 65362
# define KEY_RIGHT 65363
# define KEY_DOWN 65364
# define KEY_H 104
# define KEY_T 116
/*X11 event codes and masks used by mlx_hook*/
# define KEY_PRESS 2
# define KEY_PRESS_MASK 1
# define KEY_RELEASE 3
# define KEY_RELEASE_MASK 2
# define EXPOSE 12
# define EXPOSE_MASK 32768
# define DESTROY_NOTIFY 17
# define DEFAULT_MASK 0
/*X11 mouse events: ButtonMotionMask only reports moves while a button is down*/
# define BUTTON_PRESS 4
# define BUTTON_PRESS_MASK 4
# define BUTTON_RELEASE 5
# define BUTTON_RELEASE_MASK 8
# define MOTION_NOTIFY 6
# define BUTTON_MOTION_MASK 8192
# define MOUSE_LEFT 1
# define KEY_M 109
# define FOCUS_OUT 10
# define FOCUS_CHANGE_MASK 2097152

/*events_bonus*/
void	setup_hooks_bonus(t_window_data *data);

/*input_bonus*/
int		key_press_bonus(int keycode, t_window_data *data);
int		key_release(int keycode, t_window_data *data);
int		expose_hook(t_window_data *data);

/*loop_bonus*/
int		loop_hook_bonus(t_window_data *data);

/*camera_turn_bonus*/
int		mouse_press(int button, int x, int y, t_window_data *data);
int		mouse_release(int button, int x, int y, t_window_data *data);
int		mouse_move(int x, int y, t_window_data *data);
void	turn_camera(t_window_data *data);

/*camera_turn_bonus*/
void	turn_camera(t_window_data *data);
void	toggle_mouse_look(t_window_data *data);
int		focus_out_hook(t_window_data *data);

#endif
