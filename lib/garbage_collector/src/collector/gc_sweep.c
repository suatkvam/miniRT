/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_sweep.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 19:57:00 by akivam            #+#    #+#             */
/*   Updated: 2025/11/28 19:57:00 by akivam           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal_collector.h"
#include <stdlib.h>

/*update statistics after sweeping*/
static void	gc_update_sweep_stats(t_gc_context *contex, size_t size)
{
	contex->total_freed += size;
	contex->current_usage -= size;
	contex->free_count++;
}

/*free unreachable allocation*/
static void	gc_free_unmarked(t_gc_context *contex, t_gc_allocation *alloc)
{
	gc_alloc_detach(contex, alloc);
	gc_update_sweep_stats(contex, alloc->size);
	if (alloc->from_pool == 0)
		free(alloc->ptr);
	free(alloc);
}

/*
 *sweep phase: free all unmarked(unreachable) allocations
 *removes unmarked allocations and reset marks for next collection
 */
void	gc_sweep(t_gc_context *contex)
{
	t_gc_allocation	*current;
	t_gc_allocation	*next;

	if (!contex)
		return ;
	current = contex->all_allocations;
	while (current)
	{
		next = current->next;
		if (current->marked == 0)
			gc_free_unmarked(contex, current);
		else
			current->marked = 0;
		current = next;
	}
}
