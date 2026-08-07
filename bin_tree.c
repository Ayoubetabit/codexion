/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bin_tree.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:16:10 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/07 10:18:10 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"

int add_node(t_coder *coder, t_dongle *dongle)
{
    t_heap      *heap;

    heap = dongle->heap;
    if (!heap->current_size)
    {
        pthread_mutex_lock(&coder->mutex);
        coder->heap_idx = 0;
        pthread_mutex_unlock(&coder->mutex);
        heap->nodes[0] = coder;
        heap->current_size++;
        heap->nodes[heap->current_size] = NULL;
        return (1);
    }

    pthread_mutex_lock(&coder->mutex);
    coder->heap_idx = heap->current_size - 1;
    pthread_mutex_unlock(&coder->mutex);
    heap->nodes[heap->current_size] = coder;
    heap->current_size++;
    heapify_up(heap);
    return (1);
}

void pop_node(t_heap *heap)
{
    heap->nodes[0] = heap->nodes[heap->current_size - 1];
    heap->current_size--;
    heapify_down(heap);
}

int pick_root(t_heap *heap)
{
    t_coder     *root;

    pthread_mutex_lock(&heap->mutex);
    root = heap->nodes[0];
    pthread_mutex_unlock(&heap->mutex);
    return (root->id);
}
