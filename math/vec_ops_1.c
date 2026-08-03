/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: akivam <akivam@student.42istanbul.com.t    +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2025/10/16 18:43:19 by akivam            #+#    #+#             */
/*   Updated: 2025/10/16 18:52:22 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "math3d.h"


/*
** Adds two vectors component-wise: (a.x+b.x, a.y+b.y, a.z+b.z)
*/
t_3D_vec	vec3_add(t_3D_vec a, t_3D_vec b)
{
	t_3D_vec result;

	result.x = a.x + b.x;
	result.y = a.y + b.y;
	result.z = a.z + b.z;
	return (result);
}

/*
** Subtracts two vectors component-wise: (a.x-b.x, a.y-b.y, a.z-b.z)
*/
t_3D_vec	vec3_sub(t_3D_vec a, t_3D_vec b)
{
	t_3D_vec result;

	result.x = a.x - b.x;
	result.y = a.y - b.y;
	result.z = a.z - b.z;
	return (result);
}

/*
** Scales a vector by a scalar: (v.x*scalar, v.y*scalar, v.z*scalar)
*/
t_3D_vec	vec3_mul(t_3D_vec v, float scalar)
{
	t_3D_vec result;

	result.x = v.x * scalar;
	result.y = v.y * scalar;
	result.z = v.z * scalar;
	return (result);
}

/*
** Divides a vector by a scalar: (v.x/scalar, v.y/scalar, v.z/scalar)
** Caller is responsible for ensuring scalar != 0.
*/
t_3D_vec	vec3_div(t_3D_vec v, float scalar)
{
	t_3D_vec result;

	result.x = v.x / scalar;
	result.y = v.y / scalar;
	result.z = v.z / scalar;
	return (result);
}
