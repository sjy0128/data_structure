#ifndef HEAP_H
#define HEAP_H

#ifndef DEFAULT_HEAP_SIZE
#define DEFAULT_HEAP_SIZE 8
#endif

typedef void* element;

typedef struct Heap Heap;

Heap *heap_create(int (*comp)(element a, element b));

int heap_is_empty(const Heap *heap);

void heap_insert(Heap *heap, element data);

element heap_delete(Heap *heap);

void heap_free(Heap *heap);

#endif