/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_free.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 20:03:03 by akivam            #+#    #+#             */
/*   Updated: 2025/11/28 20:03:03 by akivam           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal_collector.h"
#include <stdlib.h>

/* update statistics after freeing*/
static void	gc_update_free_stats(t_gc_context *context, size_t size)
{
	context->total_freed += size;
	context->current_usage -= size;
	context->free_count++;
}

/*
 *main gc_free: manualyy free allocated memory
 *removes metadata and updates statistics
 */

void	gc_free(t_gc_context *context, void *ptr)
{
	t_gc_allocation	*alloc;

	if (!context || !ptr)
		return ;
	alloc = gc_find_allocation(context, ptr);
	if (!alloc)
		return ;
	gc_alloc_detach(context, alloc);
	gc_update_free_stats(context, alloc->size);
	if (alloc->from_pool == 0)
		free(alloc->ptr);
	free(alloc);
}
