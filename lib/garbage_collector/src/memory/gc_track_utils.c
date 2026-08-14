/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_track_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akivam <akivam@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 22:10:00 by akivam            #+#    #+#             */
/*   Updated: 2025/12/31 20:56:44 by akivam           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal_collector.h"
#include <stdlib.h>

/*
 * Update context statistics
 */
void	gc_update_stats(t_gc_context *contex, size_t size)
{
	contex->total_allocated += size;
	contex->current_usage += size;
	contex->allocation_count++;
	if (contex->current_usage > contex->peak_usage)
		contex->peak_usage = contex->current_usage;
}
