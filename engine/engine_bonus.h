/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:39:21 by akivam            #+#    #+#             */
/*   Updated: 2026/10/31 16:59:17 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_BONUS_H
# define ENGINE_BONUS_H

# include "types.h"
# include "engine.h"

void	move_camera(t_scene *scene, t_3D_vec direction, float speed);
t_color	calc_specular(t_hit hit, t_light light, t_3D_vec cam_pos);
#endif