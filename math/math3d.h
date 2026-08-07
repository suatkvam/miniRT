/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math3d.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 18:59:14 by akivam            #+#    #+#             */
/*   Updated: 2026/06/07 22:40:19 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATH3D_H
# define MATH3D_H

# include <math.h>

# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

typedef struct s_3D_vec
{
	float	x;
	float	y;
	float	z;
}			t_3D_vec;

/*discriminant structer*/
typedef struct s_quadratic
{
	float			a;
	float			b;
}					t_quadratic;

/*vector operations*/
t_3D_vec	vec3_add(t_3D_vec a, t_3D_vec b);
t_3D_vec	vec3_sub(t_3D_vec a, t_3D_vec b);
t_3D_vec	vec3_mul(t_3D_vec v, float scalar);
t_3D_vec	vec3_div(t_3D_vec v, float scalar);
t_3D_vec	vec3_cross(t_3D_vec a, t_3D_vec b);
float		vec3_dot(t_3D_vec a, t_3D_vec b);
float		vec3_length(t_3D_vec v);
t_3D_vec	vec3_normalize(t_3D_vec v);
t_3D_vec	vec3_negate(t_3D_vec v);

/*simple operations*/
float		maxf(float a, float b);

#endif
