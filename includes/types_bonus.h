/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/02 15:03:11 by akivam            #+#    #+#             */
/*   Updated: 2026/10/31 20:35:24 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_BONUS_H
# define TYPES_BONUS_H
# define TYPES_H

# ifndef MAX_OBJECTS
#  define MAX_OBJECTS 64
# endif

# ifndef MAX_LIGHTS
#  define MAX_LIGHTS 16
# endif

/*shared data types for miniRT- used by both parser and engine*/
# include "math3d.h"

/*RGB color values in range [0-255]*/
typedef struct s_color
{
	int	r;
	int	g;
	int	b;
}	t_color;

/* Ambient lighting - ratio [0.0-1.0], applies to all object*/
typedef struct s_ambient
{
	float	ratio;
	t_color	color;
}	t_ambient;

/*Camera - position, normalized direcyion horizontal FOV[0-180]*/
typedef struct s_camera
{
	t_3D_vec	pos;
	t_3D_vec	dir;
	float		fov;
}	t_camera;

/*Point light - position, brightness [0.0-1.0], clor unused in mandatory*/
typedef struct s_light
{
	t_3D_vec	pos;
	float		brightness;
	t_color		color;
}	t_light;

/*Plane - a point on the plane, normal vector, RGB color*/
//! kullanım: plane.point.x/y/z, plane.normal.x/y/z
typedef struct s_plane
{
	t_3D_vec	point;
	t_3D_vec	normal;
	t_color		color;
}	t_plane;

/*Objects*/

/*object type identifier for dispatch*/
//!Kullanım: if(obj.type == OBJ_SPHERE) obj.shape.sphere
typedef enum e_obj_type
{
	OBJ_SPHERE,
	OBJ_CYLINDER,
	OBJ_PLANE,
	OBJ_CONE,
	OBJ_HYPERBOLOID,
	OBJ_PARABOLOID,
	OBJ_COUNT
}	t_obj_type;

/*Sphare - center point, diameter, RGB color*/
//! KUllanım: sphere.center.x, sphere.center.y, sphere.center.z
typedef struct s_sphere
{
	t_3D_vec	center;
	float		diameter;
	t_color		color;
}	t_sphere;

/*Cylinder - center point, axis directiın, diameter, height, RGB color*/
//! KUllanım: cylinder.center.x/y/z, cylinder.axis.x/y/z,
typedef struct s_cylinder
{
	t_3D_vec	center;
	t_3D_vec	axis;
	float		diameter;
	float		height;
	t_color		color;
}	t_cylinder;

/*Cone - apex point, axis (apex to base), diameter of base, height, color*/
typedef struct s_cone
{
	t_3D_vec	apex;
	t_3D_vec	axis;
	float		diameter;
	float		height;
	t_color		color;
}	t_cone;

/*Hyperboloid - center, axis, throat diameter, slope, height, color*/
typedef struct s_hyperboloid
{
	t_3D_vec	center;
	t_3D_vec	axis;
	float		diameter;
	float		slope;
	float		height;
	t_color		color;
}	t_hyperboloid;

/*Paraboloid - vertex, axis, base diameter, height, color*/
typedef struct s_paraboloid
{
	t_3D_vec	vertex;
	t_3D_vec	axis;
	float		diameter;
	float		height;
	t_color		color;
}	t_paraboloid;


/*Union of all shape types - only one activate at a time*/
//! Kullanım: obj.shape.sphere / obj.shape.cylinder / obj.shape.plane
typedef union u_shape
{
	t_sphere		sphere;
	t_cylinder		cylinder;
	t_plane			plane;
	t_cone			cone;
	t_hyperboloid	hyperboloid;
	t_paraboloid	paraboloid;
}	t_shape;

/*Generic object - type tag + shape data*/
//! Kullanım: obj.typle ile hangisi aktif, obj.shape ile dataya eriş
typedef struct s_object
{
	t_obj_type	type;
	t_shape		shape;
	t_color		checker_color;
	int			checker;
}	t_object;

/*Full scene - all parsed data*/
//! Kullanım: scene.ambient, scene.camera, scene.object[i], scene.lights[i]
typedef struct s_scene
{
	t_ambient	ambient;
	t_camera	camera;
	t_light		light[MAX_LIGHTS];
	int			light_count;
	t_object	objects[MAX_OBJECTS];
	int			obj_count;
}	t_scene;

#endif
