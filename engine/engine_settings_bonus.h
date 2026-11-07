/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_settings_bonus.h                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 18:42:43 by akivam            #+#    #+#             */
/*   Updated: 2026/11/07 21:10:00 by akivam           ###   ########.fr       */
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

/* Camera speed in scene units per second (scaled by the frame time) */
# ifndef MOVE_SPEED
#  define MOVE_SPEED 4.0f
# endif

/* Block size of the low quality render: 2 casts a quarter of the rays */
# ifndef LOW_QUALITY_STEP
#  define LOW_QUALITY_STEP 2
# endif

/* Longest frame time (seconds) used for movement, avoids camera jumps */
# ifndef MAX_FRAME_DT
#  define MAX_FRAME_DT 0.1f
# endif

/* Sleep of an idle loop turn in microseconds */
# ifndef IDLE_SLEEP_US
#  define IDLE_SLEEP_US 1000
# endif

/* Color of the fps overlay text (0xRRGGBB) */
# ifndef OVERLAY_COLOR
#  define OVERLAY_COLOR 0xFFFFFF
# endif

/* X11 font of the overlay text and the distance between its lines (pixels) */
# ifndef OVERLAY_FONT
#  define OVERLAY_FONT "10x20"
# endif

# ifndef OVERLAY_LINE_HEIGHT
#  define OVERLAY_LINE_HEIGHT 26
# endif

# ifndef OVERLAY_X
#  define OVERLAY_X 10
# endif

#endif