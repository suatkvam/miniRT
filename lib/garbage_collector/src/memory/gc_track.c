/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_track.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 22:02:15 by akivam            #+#    #+#             */
/*   Updated: 2025/12/08 22:30:20 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal_collector.h"
#include <stdlib.h>

/*
 * gc_track - Register externally allocated memory with GC
 *
 * contex: garbage collector context
 * ptr: pointer from external function (getcwd, strdup, readline, etc.)
 * works with any data (binary too), so the real size is unknown:
 * stats use GC_TRACK_DEFAULT_SIZE, use gc_track_sized for exact stats
 *
 * Returns: same pointer on success, NULL on failure
 *
 * Example:
 *   char *path = getcwd(NULL, 0);
 *   gc_track(gc, path);
 */
void	*gc_track(t_gc_context *contex, void *ptr)
{
	t_gc_allocation	*meta;
	size_t			size;

	if (!contex || !ptr)
		return (NULL);
	size = GC_TRACK_DEFAULT_SIZE;
	meta = gc_meta_create(ptr, size, contex->scope_depth, 0);
	if (!meta)
		return (NULL);
	if (gc_meta_register(contex, ptr, meta) != GC_SUCCESS)
	{
		free(meta);
		return (NULL);
	}
	gc_update_stats(contex, size);
	return (ptr);
}

/*
 * gc_track_sized - Track with known size
 * Use when you know exact allocation size
 *
 * Example:
 *   void *buf = malloc(1024);
 *   gc_track_sized(gc, buf, 1024);
 */
void	*gc_track_sized(t_gc_context *contex, void *ptr, size_t size)
{
	t_gc_allocation	*meta;

	if (!contex || !ptr || size == 0)
		return (NULL);
	meta = gc_meta_create(ptr, size, contex->scope_depth, 0);
	if (!meta)
		return (NULL);
	if (gc_meta_register(contex, ptr, meta) != GC_SUCCESS)
	{
		free(meta);
		return (NULL);
	}
	gc_update_stats(contex, size);
	return (ptr);
}

/*
 * gc_untrack - Remove pointer from GC tracking
 * Use before manual free()
 *
 * Example:
 *   char *path = getcwd(NULL, 0);
 *   gc_track(gc, path);
 *   gc_untrack(gc, path);
 *   free(path);
 */
void	gc_untrack(t_gc_context *contex, void *ptr)
{
	t_gc_allocation	*alloc;

	if (!contex || !ptr)
		return ;
	alloc = gc_find_allocation(contex, ptr);
	if (!alloc)
		return ;
	gc_alloc_detach(contex, alloc);
	contex->total_freed += alloc->size;
	contex->current_usage -= alloc->size;
	contex->free_count++;
	free(alloc);
}
