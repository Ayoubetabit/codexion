#include "codexion.h"


void    swap(t_heap_node * parent, t_heap_node * child)
{
    t_heap_node tmp;

    tmp = *parent;
    *parent = *child;
    *child = tmp;
}

void    heapify_up(t_heap *heap)
{
    t_heap_node     **nodes;
    int             parent_idx;
    int             child_idx;
    int             p_val;
    int             c_val;

    nodes = heap->nodes;
    child_idx = heap->current_size - 1;
    parent_idx = (child_idx - 1) / 2;
    while (1)
    {
        p_val = (get_time_ms() - nodes[parent_idx]->coder->last_compile) * -1;
        c_val = (get_time_ms() - nodes[child_idx]->coder->last_compile) * -1;
        if (c_val > p_val)
        {
            swap(nodes[parent_idx], nodes[child_idx]);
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
    t_heap_node     **nodes;
    int             parent_idx;
    int             child_idx;
    int             p_val;
    int             c_val;

    nodes = heap->nodes;
    parent_idx = 0;
    child_idx = 
    while(1)
}
