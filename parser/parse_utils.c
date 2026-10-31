/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: harici <harici@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/15 01:05:41 by harici            #+#    #+#             */
/*   Updated: 2026/10/31 04:41:01 by harici           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "libft.h"
#include <fcntl.h>
#include <unistd.h>

/*
** Returns the part of the path after the last '/', or the whole path if
** there is none. Working on the basename matters: "scenes/.rt" ends in
** ".rt" as a whole string, but its basename is ".rt", which is not a
** valid scene name.
*/
static char	*get_filename(char *path)
{
	char	*last_slash;

	last_slash = ft_strrchr(path, '/');
	if (last_slash)
		return (last_slash + 1);
	return (path);
}

/*
** True when the basename ends in ".rt" and has at least one character
** before it, so a file called plainly ".rt" is rejected.
*/
static int	has_rt_extension(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	return (ft_strncmp(&filename[len - 3], ".rt", 3) == 0);
}

/*
** open() succeeds on directories, so a directory named "scene.rt" would
** pass every other check and only fail later, deep in the lexer. A
** one-byte read settles it: it returns -1 on a directory. An empty
** regular file reads 0, which is fine here; the parser reports that.
** O_NONBLOCK keeps open() from hanging on a FIFO with no writer.
*/
static int	is_readable_file(char *path)
{
	int		fd;
	char	probe;

	fd = open(path, O_RDONLY | O_NONBLOCK);
	if (fd < 0)
		return (0);
	if (read(fd, &probe, 1) < 0)
		return (close(fd), 0);
	close(fd);
	return (1);
}

/*
** Validates the command line before any parsing starts. Returns 1 when
** argv[1] names a readable .rt file, otherwise prints the reason on
** stderr and returns 0.
*/
int	validate_input(int argc, char **argv)
{
	if (argc != 2)
		return (ft_err_printf("Error\nUsage: ./miniRT <scene.rt>\n"), 0);
	if (!has_rt_extension(get_filename(argv[1])))
		return (ft_err_printf("Error\nScene file must have a .rt "
				"extension\n"), 0);
	if (!is_readable_file(argv[1]))
		return (ft_err_printf("Error\nCannot open scene file: %s\n",
				argv[1]), 0);
	return (1);
}

/*
** Orientation vectors need every component in [-1, 1] and a non-zero
** length. The engine takes plane normals and cylinder axes as unit
** vectors without normalizing them, so the vector is normalized here
** rather than rejecting a file that writes 0,1,1 for 0,0.707,0.707.
*/
int	parse_direction(const char *s, t_3D_vec *dir)
{
	if (!parse_vec3(s, dir))
		return (0);
	if (dir->x < -1 || dir->x > 1 || dir->y < -1 || dir->y > 1
		|| dir->z < -1 || dir->z > 1)
		return (0);
	if (vec3_length(*dir) < 1e-6f)
		return (0);
	*dir = vec3_normalize(*dir);
	return (1);
}
