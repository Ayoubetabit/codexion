#include "codexion.h"


int add_node(t_coder *coder, t_heap *heap, int last_compile)
{
    int         i;

    i = 0;
    
    heap->nodes[0] = coder;
    coder->heap_idx = heap->current_size;
    printf("&&&&&&&&&&&&&&&&\n");
    if (!heap->nodes)
    {
        heap->nodes = &coder;
        heap->current_size++;
        heap->nodes++;
        heap->nodes = NULL;
        printf("&&&&&&&&&&&&&&&&-----\n");
        return (1);
    }
    printf("&&&&&&&&&&&&&&&&\n");
    while(heap->nodes[i])
        i++;
    coder->heap_idx = i;
    heap->nodes[i] = coder;
    heap->current_size = i;
    i++;
    heap->nodes[i] = NULL;
    heapify_down(heap);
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
