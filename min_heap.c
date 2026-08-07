/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:40 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/07 10:32:41 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"

void    swap(t_coder ** parent, t_coder ** child)
{
    t_coder *tmp;

    tmp = *parent;
    *parent = *child;
    *child = tmp;
}

void    fill_deadline(long long *deadline_1,
        long long *deadline_2, t_coder *c1, t_coder *c2)
{
    pthread_mutex_lock(&c1->mutex);
    *deadline_1 = (get_time_ms() - c1->last_compile) * -1;
    pthread_mutex_unlock(&c1->mutex);
    pthread_mutex_lock(&c2->mutex);
    *deadline_2 = (get_time_ms() - c2->last_compile) * -1;
    pthread_mutex_unlock(&c2->mutex);
}

void    fill_coders_var(int *cmp_1,
        int *cmp_2, t_coder *c1, t_coder *c2, int idx)
{
    if (!idx)
    {
        pthread_mutex_lock(&c1->mutex);
        *cmp_1 = c1->compiling_times;
        pthread_mutex_unlock(&c1->mutex);
        pthread_mutex_lock(&c2->mutex);
        *cmp_2 = c2->compiling_times;
        pthread_mutex_unlock(&c2->mutex);
    }
    else
    {
        pthread_mutex_lock(&c1->mutex);
        *cmp_1 = c1->heap_idx;
        pthread_mutex_unlock(&c1->mutex);
        pthread_mutex_lock(&c2->mutex);
        *cmp_2 = c2->heap_idx;
        pthread_mutex_unlock(&c2->mutex);
    }
}

int sched_compar(t_coder *el1, t_coder *el2, int sched)
{
    long long deadline1;
    long long deadline2;
    int         c1_var;
    int         c2_var;
    
    fill_deadline(&deadline1, &deadline2, el1, el2);
    if (sched)
    {
        if (deadline1 != deadline2)
            return (deadline1 > deadline2);
        fill_coders_var(&c1_var, &c2_var, el1, el2, 0);
        if (c1_var != c2_var)
                return (c1_var > c2_var);
        return (el1->id > el2->id);
    }
    else
    {
        fill_coders_var(&c1_var, &c2_var, el1, el2, 1);
        return (c1_var > c2_var);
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
        else if (sched_compar(nodes[fr_child_idx], nodes[sec_child_idx], heap->schedular))
            detected_child = fr_child_idx;
        else if (sched_compar(nodes[sec_child_idx], nodes[fr_child_idx], heap->schedular))
            detected_child = sec_child_idx;
        else
            break;
        swap(&heap->nodes[parent_idx], &heap->nodes[detected_child]);
        parent_idx = detected_child;
    }
}

