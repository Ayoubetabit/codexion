/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:40 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 17:17:42 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void    swap(t_coder ** parent, t_coder ** child)
{
    t_coder *tmp;

    tmp = *parent;
    *parent = *child;
    *child = tmp;
}

int sched_compar(t_coder *el1, t_coder *el2, int sched)
{
    long long deadline1;
    long long deadline2;

    deadline1 = (get_time_ms() - el1->last_compile) * -1;
    deadline2 = (get_time_ms() - el2->last_compile) * -1;
    if (sched)
    {
        if (deadline1 != deadline2)
            return (deadline1 > deadline2);
        if (el1->compiling_times != el2->compiling_times)
            return (el1->compiling_times > el2->compiling_times);
        return (el1->id > el2->id);
    }
    else
    {
        return (el1->heap_idx > el2->heap_idx);
    }
}

int check_swap(t_heap * heap)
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
    return(1);
}

void    heapify_up(t_heap *heap)
{
    t_coder         **nodes;
    int             parent_idx;
    int             child_idx;

    nodes = heap->nodes;
    if (!check_swap(heap))
        return;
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
            break;
        if (parent_idx == 0)
            break;
    }
}




void    heapify_down(t_heap *heap)
{
    t_coder         **nodes;
    int             parent_idx;
    int             fr_child_idx;
    int             sec_child_idx;
    int             detected_child;

    nodes = heap->nodes;
    if (!check_swap(heap))
        return;
    parent_idx = 0;
    while(1)
    {
        fr_child_idx = (parent_idx * 2) + 1;
        sec_child_idx = (parent_idx * 2) + 2;
        if (fr_child_idx >= heap->current_size)
            break;
        if (sec_child_idx >= heap->current_size)
            detected_child = fr_child_idx;
        if (sched_compar(nodes[fr_child_idx], nodes[sec_child_idx], heap->schedular))
            detected_child = fr_child_idx;
        else if (sched_compar(nodes[sec_child_idx], nodes[fr_child_idx], heap->schedular))
            detected_child = sec_child_idx;
        else
            break;
        swap(&heap->nodes[parent_idx], &heap->nodes[detected_child]);
        parent_idx = detected_child;
    }
}

