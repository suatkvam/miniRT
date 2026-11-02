/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_settings.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 20:11:26 by akivam            #+#    #+#             */
/*   Updated: 2026/11/02 18:01:37 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENGINE_SETTINGS_H
# define ENGINE_SETTINGS_H

# ifndef WIDTH
#  define WIDTH 1280
# endif

# ifndef HEIGHT
#  define HEIGHT 720
# endif

# define EPSILON 0.0001f

# ifndef MOVE_SPEED
#  define MOVE_SPEED 0.5f
# endif

# ifndef SHININESS
#  define SHININESS 32.0f
# endif

# ifndef SPECULAR_STRENGTH
#  define SPECULAR_STRENGTH 0.5f
# endif

# ifndef CHECKER_SIZE
#  define CHECKER_SIZE 1.0f
# endif

# ifndef BUMP_FREQUENCY
#  define BUMP_FREQUENCY 16.0f // org 8.0f
# endif

#endif
