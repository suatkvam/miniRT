/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:39:21 by akivam            #+#    #+#             */
/*   Updated: 2026/10/31 19:32:53 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_BONUS_H
# define ENGINE_BONUS_H

# include "types.h"
# include "engine.h"

# ifndef CHECKER_SIZE
#  define CHECKER_SIZE 1.0f
# endif

void	move_camera(t_scene *scene, t_3D_vec direction, float speed);
t_color	calc_specular(t_hit hit, t_light light, t_3D_vec cam_pos);
t_color checker_color (t_3D_vec current_hit_point, t_color current_hit_color, t_color checker_color);
#endif