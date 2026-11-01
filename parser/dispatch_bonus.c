/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:42:22 by harici            #+#    #+#             */
/*   Updated: 2026/11/01 21:42:06 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"
#include "libft.h"

/*
** Bonus table: same elements as the mandatory one, but L goes straight to
** parse_light, so a scene may hold up to MAX_LIGHTS colored lights.
*/
int	dispatch_line(t_parser *p, t_line *line)
{
	static const t_element	table[] = {
	{"A", parse_ambient}, {"C", parse_camera}, {"L", parse_light},
	{"sp", parse_sphere}, {"pl", parse_plane}, {"cy", parse_cylinder},
	{"co", parse_cone}, {"hy", parse_hyperboloid},
	{"pa", parse_paraboloid}, {NULL, NULL}};
	int						i;

	i = 0;
	while (table[i].id)
	{
		if (ft_strncmp(line->tokens[0], table[i].id,
				ft_strlen(table[i].id) + 1) == 0)
			return (table[i].parse(p, line));
		i++;
	}
	return (parse_fail(p, "unknown element type"));
}
