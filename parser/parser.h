/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 01:09:11 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:41:58 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "types.h"
# include "lexer.h"

/*
** State shared by the element parsers while one file is read. error is
** set by parse_fail and printed with the line number by the caller; the
** has_ flags enforce that A and C appear exactly once.
*/
typedef struct s_parser
{
	t_scene		*scene;
	const char	*error;
	int			has_ambient;
	int			has_camera;
}				t_parser;

/*parser*/
int	parse_fail(t_parser *p, const char *message);

/*parse_scene*/
int	parse_ambient(t_parser *p, t_line *line);
int	parse_camera(t_parser *p, t_line *line);
int	parse_light(t_parser *p, t_line *line);

/*parse_objects*/
int	parse_sphere(t_parser *p, t_line *line);
int	parse_plane(t_parser *p, t_line *line);
int	parse_cylinder(t_parser *p, t_line *line);

/*parse_utils*/
int	validate_input(int argc, char **argv);
int	parse_direction(const char *s, t_3D_vec *dir);

/*parse_values*/
int	parse_float(const char *s, float *out);
int	parse_vec3(const char *s, t_3D_vec *out);
int	parse_color(const char *s, t_color *out);

#endif
