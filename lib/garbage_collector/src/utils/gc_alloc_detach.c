/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_alloc_detach.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 00:00:00 by akivam            #+#    #+#             */
/*   Updated: 2026/07/13 00:00:00 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal_collector.h"

/*remove allocation from global doubly-linked list*/
void	gc_alloc_remove_from_list(t_gc_context *contex, t_gc_allocation *alloc)
{
	if (alloc->prev)
		alloc->prev->next = alloc->next;
	else
		contex->all_allocations = alloc->next;
	if (alloc->next)
		alloc->next->prev = alloc->prev;
	else
		contex->all_allocations_tail = alloc->prev;
}

/*remove allocation from one scope's singly-linked list, returns 1 if found*/
static int	gc_scope_remove(t_gc_scope *scope, t_gc_allocation *alloc)
{
	t_gc_allocation	*current;
	t_gc_allocation	*prev;

	prev = NULL;
	current = scope->first;
	while (current)
	{
		if (current == alloc)
		{
			if (prev)
				prev->scope_next = current->scope_next;
			else
				scope->first = current->scope_next;
			if (scope->last == current)
				scope->last = prev;
			scope->allocation_count--;
			return (1);
		}
		prev = current;
		current = current->scope_next;
	}
	return (0);
}

/*remove allocation from whichever scope holds it (search all scopes)*/
void	gc_alloc_remove_from_scopes(t_gc_context *contex,
		t_gc_allocation *alloc)
{
	t_gc_scope	*scope;

	scope = contex->current_scope;
	while (scope)
	{
		if (gc_scope_remove(scope, alloc))
			return ;
		scope = scope->prev;
	}
}

/*detach allocation from every gc structure (global list, scopes, hash)*/
void	gc_alloc_detach(t_gc_context *contex, t_gc_allocation *alloc)
{
	gc_alloc_remove_from_list(contex, alloc);
	gc_alloc_remove_from_scopes(contex, alloc);
	gc_hash_remove(contex, alloc->ptr);
}
