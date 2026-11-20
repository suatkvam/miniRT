/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 20:55:03 by harici            #+#    #+#             */
/*   Updated: 2026/11/20 22:14:13 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EVENTS_BONUS_H
# define EVENTS_BONUS_H

# include "../mlx/mlx.h"
# include "render_bonus.h"

/*X11 keysym*/
# define KEY_ESC 65307
# define KEY_TAB 65289
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_Q 113
# define KEY_F 102
# define KEY_H 104
# define KEY_T 116
# define KEY_M 109
# define KEY_I 105
# define KEY_I_TR 697
# define KEY_J 106
# define KEY_K 107
# define KEY_L 108
# define KEY_O 111
# define KEY_U 117
# define KEY_LEFT 65361
# define KEY_UP 65362
# define KEY_RIGHT 65363
# define KEY_DOWN 65364

/*X11 event codes and masks used by mlx_hook*/
# define KEY_PRESS 2
# define KEY_PRESS_MASK 1
# define KEY_RELEASE 3
# define KEY_RELEASE_MASK 2
# define EXPOSE 12
# define EXPOSE_MASK 32768
# define DESTROY_NOTIFY 17
# define DEFAULT_MASK 0
# define FOCUS_OUT 10
# define FOCUS_CHANGE_MASK 2097152

/*Bits of t_view.keys: which keys are held down*/
# define KEY_FLAG_FORWARD 1
# define KEY_FLAG_BACK 2
# define KEY_FLAG_LEFT 4
# define KEY_FLAG_RIGHT 8
# define KEY_FLAG_OBJ_LEFT 16
# define KEY_FLAG_OBJ_RIGHT 32
# define KEY_FLAG_OBJ_FORWARD 64
# define KEY_FLAG_OBJ_BACK 128
# define KEY_FLAG_OBJ_UP 256
# define KEY_FLAG_OBJ_DOWN 512

/*events_bonus*/
void	setup_hooks_bonus(t_window_data *data);
int		key_to_flag(int keycode);

/*input_bonus*/
int		key_press_bonus(int keycode, t_window_data *data);
int		key_release(int keycode, t_window_data *data);
int		expose_hook(t_window_data *data);

/*loop_bonus*/
int		loop_hook_bonus(t_window_data *data);

/*camera_turn_bonus*/
void	turn_camera(t_window_data *data);
void	toggle_mouse_look(t_window_data *data);
int		focus_out_hook(t_window_data *data);

/*object_move_bonus*/
void	move_selection(t_window_data *data, float dt);
void	select_next(t_window_data *data);

#endif