/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: akivam <akivam@student.42istanbul.com.t    +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2025/10/16 18:43:19 by akivam            #+#    #+#             */
/*   Updated: 2025/10/16 18:52:29 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "math3d.h"


/*
** Computes the dot product of two vectors: a.x*b.x + a.y*b.y + a.z*b.z
** Measures how much two vectors point in the same direction.
*/
float	vec3_dot(t_3D_vec a, t_3D_vec b)
{
	return (a.x * b.x + a.y * b.y + a.z * b.z);
}

/*
** Computes the cross product of two vectors, yielding a new vector
** perpendicular to both a and b (right-hand rule).
*/
t_3D_vec	vec3_cross(t_3D_vec a, t_3D_vec b)
{
	t_3D_vec result;

	result.x = a.y * b.z - a.z * b.y;
	result.y = a.z * b.x - a.x * b.z;
	result.z = a.x * b.y - a.y * b.x;
	return (result);
}

/*
** Computes the magnitude (length) of a vector: sqrt(x^2 + y^2 + z^2)
*/
float	vec3_length(t_3D_vec v)
{
	return (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z));
}

/*
** Returns the opposite vector: (-v.x, -v.y, -v.z)
*/
t_3D_vec	vec3_negate(t_3D_vec v)
{
	t_3D_vec result;

	result.x = v.x * -1;
	result.y = v.y * -1;
	result.z = v.z * -1;
	return (result);
}

/*
** Returns a unit-length (length = 1) vector pointing in the same
** direction as v. Returns the zero vector if v has zero length,
** to avoid dividing by zero.
*/
t_3D_vec	vec3_normalize(t_3D_vec v)
{
	float length;
	t_3D_vec result;

	length = vec3_length(v);
	if (length == 0.0f)
	{
		result.x = 0.0f;
		result.y = 0.0f;
		result.z = 0.0f;
		return (result);
	}
	result.x = v.x / length;
	result.y = v.y / length;
	result.z = v.z / length;
	return (result);
}
