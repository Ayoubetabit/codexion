#include "codexion.h"


int add_node(t_coder *coder, t_heap *heap)
{
    int         i;
    t_heap_node *node;

    i = 0;
    node = malloc(sizeof(t_heap_node));
    node->coder = coder;
    if (!heap->nodes[0])
    {
        node->heap_idx = heap->current_size;
        heap->nodes[0] = node;
        heap->current_size++;
        heap->nodes[1] = NULL;
        return (1);
    }
    while(heap->nodes)
    {
        heap->nodes++;
        i++;
    }
    node->heap_idx = i;
    heap->nodes = node;
    heap->current_size = i;
    heap->nodes++;
    heap->nodes = NULL;
}

void pop_node(t_heap *heap)
{
    heap->nodes[0] = heap->nodes[heap->current_size - 1];
}
