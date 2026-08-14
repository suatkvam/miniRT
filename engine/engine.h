/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/07 22:06:23 by akivam            #+#    #+#             */
/*   Updated: 2026/08/03 17:53:45 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_H
# define ENGINE_H

# include "engine_settings.h"
# include "types.h"

# define TRUE 1
# define FALSE 0

typedef int			t_bool;

/*Ray*/

/*Ray - origin point and normalize direction*/
typedef struct s_ray
{
	t_3D_vec		origin;
	t_3D_vec		dir;
}					t_ray;

/*Camera*/

/* Camera local basis vectors - derived from camera.dir at render time */
typedef struct s_camera_vectors
{
	t_3D_vec		forward;
	t_3D_vec		right;
	t_3D_vec		up;
}					t_camera_vectors;

/* Viewport dimensions (width, height) at 1 unit distance from camera */
typedef struct s_viewport
{
	float			width;
	float			height;
}					t_viewport;

/*Hit - intersection result, distance, point, nomrmal, color*/
typedef struct s_hit
{
	float			t;
	t_3D_vec		point;
	t_3D_vec		normal;
	t_color			color;
}					t_hit;

/*cylender caps*/
typedef struct s_cap_hit
{
	float			t;
	t_bool			is_top;
}					t_cap_hit;

/*wrapper for objects*/
typedef t_bool		(*t_intersect_func)(t_ray ray, t_object object, t_hit *hit);

/*ray functions*/
t_ray				init_ray(t_3D_vec origin, t_3D_vec dir);
t_3D_vec			ray_at(t_ray ray, float t);

/*camera prepare render fuction*/
t_camera_vectors	get_camera_vec(t_3D_vec dir);
float				get_viewport_height(float fov);
float				get_viewport_width(float get_viewport_height);

/*generate ray*/
t_3D_vec			get_ndc(int x, int y);
t_viewport			get_viewport(float fov);
t_ray				generate_ray(int x, int y, t_camera camera,
						t_camera_vectors cam_vec);

/*intercestion - objects*/

/*sphere*/
t_bool				intersect_sphere(t_ray ray, t_sphere sphere, t_hit *hit);

/*plane*/
t_bool				intersect_plane(t_ray ray, t_plane plane, t_hit *hit);

/*cylinder*/
t_3D_vec			get_perpendicular(t_3D_vec vec, t_3D_vec axis);
t_bool				solve_t(t_3D_vec dir_perp, t_3D_vec orgin_perp,
						float radius, float *t);
t_bool				is_within_height(t_ray ray, t_cylinder cylinder, float t);
t_bool				intersect_cylinder(t_ray ray, t_cylinder cylinder,
						t_hit *hit);
t_3D_vec			get_cylinder_normal(t_3D_vec hit_point,
						t_cylinder cylinder);
t_bool				intersect_caps(t_ray ray, t_cylinder cylinder,
						t_cap_hit *cap);

/*scene dispatcher*/
t_bool				intersect_scene(t_ray ray, t_scene *scene,
						t_hit *closest_hit);

/*lighthing*/

/*ambient-light*/
t_color				calc_ambient(t_hit hit, t_ambient ambient);

/*diffuse_lighting*/
t_color				calc_diffuse(t_hit hit, t_light light);

t_color				calc_lighting(t_hit hit, t_scene *scene);

t_color				clam_color(t_color color);

/*shadow*/
t_bool				is_in_shadow(t_hit hit, t_light light, t_scene *scene);

#endif