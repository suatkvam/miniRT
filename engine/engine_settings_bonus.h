/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_settings_bonus.h                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 18:42:43 by akivam            #+#    #+#             */
/*   Updated: 2026/11/02 18:43:34 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_SETTINGS_BONUS_H
# define ENGINE_SETTINGS_BONUS_H

/*
** Tunable values of the bonus features. Each one is guarded with #ifndef
** so it can be overridden from the compiler command line (-DNAME=value)
** without touching this file. Mandatory code never includes this header.
*/

/*move speed for camera movment*/

# ifndef MOVE_SPEED
#  define MOVE_SPEED 0.5f
# endif

/* Phong highlight: higher shininess = smaller, sharper glint */
# ifndef SHININESS
#  define SHININESS 32.0f
# endif

/* Phong highlight: how bright the glint is, 0 = none */
# ifndef SPECULAR_STRENGTH
#  define SPECULAR_STRENGTH 0.5f
# endif

/* Checkerboard: edge length of one cell, in scene units */
# ifndef CHECKER_SIZE
#  define CHECKER_SIZE 1.0f
# endif

/* Bump map: density of the bumps, the pattern repeats every 2*pi/f units */
# ifndef BUMP_FREQUENCY
#  define BUMP_FREQUENCY 8.0f
# endif

#endif