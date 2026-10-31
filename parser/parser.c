/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:41:27 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:41:27 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

/*
** Records why the current line was rejected and returns 0, so element
** parsers can write: return (parse_fail(p, "..."));
*/
int	parse_fail(t_parser *p, const char *message)
{
	p->error = message;
	return (0);
}
