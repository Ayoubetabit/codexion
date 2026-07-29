#include "codexion.h"


int add_node(t_coder *coder, t_dongle *dongle)
{
    int         i;
    t_heap      *heap;

    i = 0;
    heap = dongle->heap;
    // printf("request_dongle ==> c_id %d c_idx %d\n", heap->nodes[0]->id, heap->nodes[0]->heap_idx);
    if (!heap->current_size)
    {
        heap->nodes[0] = coder;
        heap->current_size++;
        heap->nodes[heap->current_size] = NULL;
        // printf("%d added as first and out d_%d \n", coder->id, dongle->id);
        return (1);
    }
    while(i < heap->capacity - 1)
        i++;
    coder->heap_idx = i;
    heap->nodes[i] = coder;
    heap->current_size = i + 1;
    // printf("%d added as second and out d_%d \n\n\n", coder->id, dongle->id);
    i = 0;
    heapify_up(heap);
    i = 0;

    return (1);
}

void pop_node(t_heap *heap)
{
    heap->nodes[0] = heap->nodes[heap->current_size - 1];
}

t_coder *pick_root(t_heap *heap)
{
    t_coder     *root;
    int         i;

    root = heap->nodes[0];
    pop_node(heap);
    heapify_down(heap);
    i  = 0;
    heap->current_size--;
    return (root);
}
