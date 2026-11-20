/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 20:39:21 by akivam            #+#    #+#             */
/*   Updated: 2026/11/18 19:10:10 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_BONUS_H
# define ENGINE_BONUS_H

# include "engine.h"
# include "engine_settings_bonus.h"
# include "types_bonus.h"

typedef struct s_quadratic_coefs
{
	float			a;
	float			b;
	float			c;
}					t_quadratic_coefs;

typedef struct s_quadric
{
	t_3D_vec		origin;
	t_3D_vec		axis;
	float			qa;
	float			qb;
	float			qc;
	float			s_min;
	float			s_max;
	t_color			color;
}					t_quadric;

void				move_camera(t_scene *scene, t_3D_vec direction,
						float speed);
t_color				calc_specular(t_hit hit, t_light light, t_3D_vec cam_pos);
t_color				checker_color(t_3D_vec current_hit_point,
						t_color current_hit_color, t_color checker_color);

/*quadric ops*/
t_bool				solve_quadric(t_ray ray, t_quadric quadric, float *t);
t_3D_vec			quadric_normal(t_quadric quadric, t_3D_vec point,
						t_3D_vec dir);
t_bool				intersect_quadric(t_ray ray, t_quadric quadric, t_hit *hit);
t_quadric			cone_to_quadric(t_cone cone);
t_quadric			hyperboloid_to_quadric(t_hyperboloid hyperboloid);
t_quadric			paraboloid_to_quadric(t_paraboloid paraboloid);
t_bool				wrap_cone(t_ray ray, t_object obj, t_hit *hit);
t_bool				wrap_hyperboloid(t_ray ray, t_object obj, t_hit *hit);
t_bool				wrap_paraboloid(t_ray ray, t_object obj, t_hit *hit);

/*bump map texture*/
void				apply_texture(t_hit *hit, t_object *object);

t_intersect_func	get_intersect_func(t_obj_type type);

/*camera turn*/
void				rotate_camera(t_scene *scene, float yaw, float pitch);

/* object and light selection*/
void				move_selected(t_scene *scene, int selected, t_3D_vec delta);
int					next_selection(t_scene *scene, int selected);
#endif
