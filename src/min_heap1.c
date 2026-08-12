/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 12:15:57 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 20:40:29 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap(t_coder **parent, t_coder **child)
{
	t_coder	*tmp;

	tmp = *parent;
	*parent = *child;
	*child = tmp;
}

static int	check_swap(t_heap *heap)
{
	if (heap->current_size < 2)
		return (0);
	if (heap->current_size < 3)
	{
		if (sched_compar(heap->nodes[0], heap->nodes[1], heap->schedular))
		{
			swap(&heap->nodes[0], &heap->nodes[1]);
			return (0);
		}
		else
			return (0);
	}
	else
		return (1);
}

static int	detect_child(int fr_child_idx, int sec_child_idx, t_heap *heap)
{
	int		detected_child;
	t_coder	**nodes;

	nodes = heap->nodes;
	detected_child = -1;
	if (sec_child_idx >= heap->current_size)
		detected_child = fr_child_idx;
	else if (sched_compar(nodes[fr_child_idx],
			nodes[sec_child_idx], heap->schedular))
		detected_child = fr_child_idx;
	else if (sched_compar(nodes[sec_child_idx],
			nodes[fr_child_idx], heap->schedular))
		detected_child = sec_child_idx;
	return (detected_child);
}

void	heapify_up(t_heap *heap)
{
	t_coder	**nodes;
	int		parent_idx;
	int		child_idx;

	nodes = heap->nodes;
	if (!check_swap(heap))
		return ;
	child_idx = heap->current_size - 1;
	parent_idx = (child_idx - 1) / 2;
	while (1)
	{
		if (sched_compar(nodes[parent_idx], nodes[child_idx], heap->schedular))
		{
			swap(&nodes[parent_idx], &nodes[child_idx]);
			child_idx = parent_idx;
			parent_idx = (child_idx - 1) / 2;
		}
		else
			break ;
		if (parent_idx == 0)
			break ;
	}
}

void	heapify_down(t_heap *heap)
{
	int		parent_idx;
	int		fr_child_idx;
	int		sec_child_idx;
	int		detected_child;

	if (!check_swap(heap))
		return ;
	parent_idx = 0;
	while (1)
	{
		fr_child_idx = (parent_idx * 2) + 1;
		sec_child_idx = (parent_idx * 2) + 2;
		if (fr_child_idx >= heap->current_size)
			break ;
		detected_child = detect_child(fr_child_idx, sec_child_idx, heap);
		if (detected_child == -1)
			break ;
		swap(&heap->nodes[parent_idx], &heap->nodes[detected_child]);
		parent_idx = detected_child;
	}
}
