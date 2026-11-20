/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:50:15 by akivam            #+#    #+#             */
/*   Updated: 2026/11/20 22:14:40 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "events_bonus.h"
 
/*
** Camera movement keys: W A S D and the arrow keys. 0 for any other key.
*/
static int	camera_key_flag(int keycode)
{
	if (keycode == KEY_W || keycode == KEY_UP)
		return (KEY_FLAG_FORWARD);
	if (keycode == KEY_S || keycode == KEY_DOWN)
		return (KEY_FLAG_BACK);
	if (keycode == KEY_A || keycode == KEY_LEFT)
		return (KEY_FLAG_LEFT);
	if (keycode == KEY_D || keycode == KEY_RIGHT)
		return (KEY_FLAG_RIGHT);
	return (0);
}
 
/*
** Keys that move the selected object or light: J and L left and right,
** I and K away from and toward the camera, U and O up and down. 0 for any
** other key.
*/
static int	object_key_flag(int keycode)
{
	if (keycode == KEY_J)
		return (KEY_FLAG_OBJ_LEFT);
	if (keycode == KEY_L)
		return (KEY_FLAG_OBJ_RIGHT);
	if (keycode == KEY_I || keycode == KEY_I_TR)
		return (KEY_FLAG_OBJ_FORWARD);
	if (keycode == KEY_K)
		return (KEY_FLAG_OBJ_BACK);
	if (keycode == KEY_U)
		return (KEY_FLAG_OBJ_UP);
	if (keycode == KEY_O)
		return (KEY_FLAG_OBJ_DOWN);
	return (0);
}

/*
** Maps a held key to its bit in t_view.keys, or 0 for any other key. The
** camera keys and the object keys live in separate tables, this is the one
** place that asks both.
*/
int key_to_flag(int keycode)
{
	int	flag;

	flag = camera_key_flag(keycode);
	if (flag)
		return (flag);
	return (object_key_flag(keycode));
}