#include "codexion.h"


int add_node(t_coder *coder, t_dongle *dongle)
{
    int         i;
    t_heap      *heap;

    i = 0;
    heap = dongle->heap;
    // printf("request_dongle ==> c_id %d c_idx %d\n", heap->nodes[0]->id, heap->nodes[0]->heap_idx);
    if (!heap->nodes[0])
    {
        heap->nodes[0] = coder;
        heap->current_size++;
        heap->nodes[heap->current_size] = NULL;
        printf("%d added as first and out d_%d \n", coder->id, dongle->id);
        return (1);
    }
    while(i < heap->capacity - 1)
        i++;
    coder->heap_idx = i;
    heap->nodes[i] = coder;
    heap->current_size = i + 1;
    printf("%d added as second and out d_%d \n\n\n", coder->id, dongle->id);
    i = 0;
    while(i < heap->capacity)
    {
        printf("before heap_up ==> c_id %d c_idx %d d_id %d deadline %lld\n", heap->nodes[i]->id, heap->nodes[i]->heap_idx, dongle->id, (get_time_ms() - heap->nodes[i]->last_compile));
        i++;
    }
    heapify_up(heap);
    printf("--------------\n");
    i = 0;
    while(i < heap->capacity)
    {
        printf("after heap_up ==> c_id %d c_idx %d d_id %d deadline %lld\n", heap->nodes[i]->id, heap->nodes[i]->heap_idx, dongle->id, (get_time_ms() - heap->nodes[i]->last_compile));
        i++;
    }
    return (1);
}

void pop_node(t_heap *heap)
{
    heap->nodes[0] = heap->nodes[heap->current_size - 1];
}

t_coder *pick_root(t_heap *heap)
{
    t_coder     *root;

    root = heap->nodes[0];
    pop_node(heap);
    heapify_down(heap);
    heap->current_size--;
    return (root);
}
