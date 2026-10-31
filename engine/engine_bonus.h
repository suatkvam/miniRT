/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:39:21 by akivam            #+#    #+#             */
/*   Updated: 2026/10/31 21:16:25 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_BONUS_H
# define ENGINE_BONUS_H

# include "types_bonus.h"
# include "engine.h"

# ifndef CHECKER_SIZE
#  define CHECKER_SIZE 1.0f
# endif

typedef struct s_quadric
{
	t_3D_vec	origin;		/* apex / center / vertex */
	t_3D_vec	axis;
	float		qa;		/* A */
	float		qb;		/* B */
	float		qc;		/* C */
	float		s_min;
	float		s_max;
}	t_quadric;

void	move_camera(t_scene *scene, t_3D_vec direction, float speed);
t_color	calc_specular(t_hit hit, t_light light, t_3D_vec cam_pos);
t_color checker_color (t_3D_vec current_hit_point, t_color current_hit_color, t_color checker_color);

t_bool	solve_quadric(t_ray ray, t_quadric q, float *t);

t_quadric	cone_to_quadric(t_cone c);
t_quadric	hyperboloid_to_quadric(t_hyperboloid h);
t_quadric	paraboloid_to_quadric(t_paraboloid p);
t_bool		solve_quandric(t_ray ray, t_quadric q, t_hit *hit);
t_3D_vec	quadric_normal(t_quadric q, t_3D_vec point, t_3D_vec dir);
t_bool		intersect_quadric(t_ray ray, t_object obj, t_hit *hit);
t_bool		wrap_cone(t_ray ray, t_object obj, t_hit *hit);
t_bool		wrap_hyperboloid(t_ray ray, t_object object, t_hit *hit);
t_bool		wrap_paraboloid(t_ray ray, t_object obh, t_hit *hit);

#endif