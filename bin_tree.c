/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bin_tree.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:16:10 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 17:22:56 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int add_node(t_coder *coder, t_dongle *dongle)
{
    t_heap      *heap;

    heap = dongle->heap;
    if (!heap->current_size)
    {
        coder->heap_idx = 0;
        heap->nodes[0] = coder;
        heap->current_size++;
        heap->nodes[heap->current_size] = NULL;
        return (1);
    }

    coder->heap_idx = heap->current_size - 1;
    heap->nodes[heap->current_size] = coder;
    heap->current_size++;
    heapify_up(heap);
    return (1);
}

void pop_node(t_heap *heap)
{
    heap->nodes[0] = heap->nodes[heap->current_size - 1];
    heap->current_size--;
}

t_coder *pick_root(t_heap *heap)
{
    t_coder     *root;

    root = heap->nodes[0];
    pop_node(heap);
    heapify_down(heap);
    return (root);
}
