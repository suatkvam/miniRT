/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 01:09:11 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:41:01 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "types.h"

/*parse_utils*/
int	validate_input(int argc, char **argv);
int	parse_direction(const char *s, t_3D_vec *dir);

/*parse_values*/
int	parse_float(const char *s, float *out);
int	parse_vec3(const char *s, t_3D_vec *out);
int	parse_color(const char *s, t_color *out);

#endif
