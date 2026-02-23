#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

typedef struct Node {
    element data;
    struct Node *next;
} Node;

struct Queue {
    int size;
    Node *front, *rear;
    void (*destroy)(element data);
};

static Node *node_create(element data) {
    Node *node = (Node *)malloc(sizeof(Node));
    if(!node) {
        printf("Malloc Failed\n");
        exit(1);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

Queue *queue_create(void (*destroy)(element data)) {
    Queue *qu = (Queue *)malloc(sizeof(Queue));
    if(!qu) {
        printf("Malloc Failed\n");
        exit(1);
    }
    qu->size = 0;
    qu->front = qu->rear = NULL;
    qu->destroy = destroy;
    return qu;
}

int queue_size(const Queue *qu) {
    return qu->size;
}

int queue_is_empty(const Queue *qu) {
    return !qu->size;
}

void queue_enqueue(Queue *qu, element data) {
    Node *node = node_create(data);
    if(!queue_is_empty(qu)) qu->rear->next = node;
    else qu->front = node;
    qu->rear = node;
    qu->size++;
}

element queue_dequeue(Queue *qu) {
    if(queue_is_empty(qu)) return NULL;
    Node *node = qu->front;
    element data = node->data;
    if(!(qu->front = node->next)) qu->rear = NULL;
    free(node);
    qu->size--;
    return data;
}

void queue_free(Queue *qu) {
    element temp;
    while(!queue_is_empty(qu)) {
        temp = queue_dequeue(qu);
        if(qu->destroy) qu->destroy(temp);
    }
    free(qu);
}