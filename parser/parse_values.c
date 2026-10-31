/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_values.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 04:40:12 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:40:12 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"
#include <float.h>

/*
** Reads a decimal number at *s - optional sign, digits, optional fraction -
** and leaves *s just past it. Exponents, hex and "inf" are not accepted:
** a scene file has no use for them. Returns 0 when no digit was found or
** the value does not fit in a float.
*/
static int	read_float(const char **s, float *out)
{
	double	value;
	double	scale;
	int		sign;
	int		digits;

	sign = 1;
	if (**s == '-' || **s == '+')
		sign = 1 - 2 * (*(*s)++ == '-');
	value = 0;
	digits = 0;
	while (ft_isdigit(**s) && ++digits)
		value = value * 10 + (*(*s)++ - '0');
	if (**s == '.')
	{
		(*s)++;
		scale = 1;
		while (ft_isdigit(**s) && ++digits)
		{
			scale /= 10;
			value += (*(*s)++ - '0') * scale;
		}
	}
	*out = sign * value;
	return (digits > 0 && value <= FLT_MAX);
}

/*
** A single number filling the whole token, so "12.6abc" is rejected.
*/
int	parse_float(const char *s, float *out)
{
	return (read_float(&s, out) && *s == '\0');
}

/*
** Exactly three comma-separated numbers: "1,,2", "1,2" and "1,2,3," all
** fail. The comma after each read is consumed only when it is there, so
** the walk never runs past the terminator.
*/
int	parse_vec3(const char *s, t_3D_vec *out)
{
	return (read_float(&s, &out->x) && *s++ == ','
		&& read_float(&s, &out->y) && *s++ == ','
		&& read_float(&s, &out->z) && *s == '\0');
}

/*
** One color channel: plain digits, no sign, at most three of them so the
** value cannot overflow before the range check.
*/
static int	read_channel(const char **s, int *out)
{
	int	digits;

	*out = 0;
	digits = 0;
	while (ft_isdigit(**s))
	{
		if (++digits > 3)
			return (0);
		*out = *out * 10 + (*(*s)++ - '0');
	}
	return (digits > 0 && *out <= 255);
}

int	parse_color(const char *s, t_color *out)
{
	return (read_channel(&s, &out->r) && *s++ == ','
		&& read_channel(&s, &out->g) && *s++ == ','
		&& read_channel(&s, &out->b) && *s == '\0');
}
