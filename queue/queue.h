#ifndef QUEUE_H
#define QUEUE_H

typedef void* element;

typedef struct Queue Queue;

Queue *queue_create(void (*destroy)(element data));

int queue_size(const Queue *qu);

int queue_is_empty(const Queue *qu);

void queue_enqueue(Queue *qu, element data);

element queue_dequeue(Queue *qu);

void queue_free(Queue *qu);

#endif