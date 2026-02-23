#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

struct Heap {
    int (*comp)(element a, element b);
    int size, count;
    element *data;
};

static void heap_realloc(Heap *heap) {
    element *temp = heap->data;
    heap->data = (element *)realloc(heap->data, sizeof(element) * (heap->size *= 2));
    if(!heap->data) {
        free(temp);
        printf("Realloc Failed\n");
        exit(1);
    }
}

Heap *heap_create(int (*comp)(const element a, const element b)) {
    Heap *heap = (Heap *)malloc(sizeof(Heap));
    heap->comp = comp;
    heap->count = 0;
    heap->data = (element *)malloc(sizeof(element) * (heap->size = DEFAULT_HEAP_SIZE));
    if(!heap->data) {
        printf("Malloc Failed\n");
        exit(1);
    }
    return heap;
}

int heap_is_empty(const Heap *heap) {
    return !heap->count;
}

void heap_insert(Heap *heap, element data) {
    int i = ++heap->count;
    if(heap->count == heap->size) heap_realloc(heap);
    while(i > 1 && heap->comp(data, heap->data[i / 2])) {
        heap->data[i] = heap->data[i / 2];
        i /= 2;
    }
    heap->data[i] = data;
}

element heap_delete(Heap *heap) {
    if(!heap->count) return NULL;
    int i = 1, child;
    element return_data = heap->data[1], data = heap->data[heap->count--];
    while(1) {
        child = i * 2;
        if(child > heap->count) break;
        if(child + 1 <= heap->count && heap->comp(heap->data[child + 1], heap->data[child])) child++;
        if(!heap->comp(heap->data[child], data)) break;
        heap->data[i] = heap->data[child];
        i = child;
    }
    heap->data[i] = data;
    return return_data;
}

void heap_free(Heap *heap) {
    free(heap->data);
    free(heap);
}