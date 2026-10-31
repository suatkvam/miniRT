/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:42:22 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:42:22 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"

/*
** Capital-letter elements may be declared only once. A and C track that
** themselves; for L the rule lives here, so the bonus table can allow
** several lights with the same parse_light.
*/
static int	parse_single_light(t_parser *p, t_line *line)
{
	if (p->scene->light_count > 0)
		return (parse_fail(p, "light (L) declared more than once"));
	return (parse_light(p, line));
}

/*
** Picks the parser for a line by its first token. The comparison
** includes the terminator, so "spx" or "s" do not match "sp".
*/
int	dispatch_line(t_parser *p, t_line *line)
{
	static const t_element	table[] = {
	{"A", parse_ambient}, {"C", parse_camera}, {"L", parse_single_light},
	{"sp", parse_sphere}, {"pl", parse_plane}, {"cy", parse_cylinder},
	{NULL, NULL}};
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
