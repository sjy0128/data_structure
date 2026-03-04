#include <stdlib.h>
#include "error.h"
#include "deque.h"

typedef struct Node {
    element data;
    struct Node *next, *prev;
} Node;

struct Deque {
    int size;
    Node *front, *rear;
    void (*destroy)(element data);
};

static Node *create_node(element data) {
    Node *n = (Node *)malloc(sizeof(Node));
    if(!n) error("Malloc Failed Error");
    n->data = data;
    n->next = n->prev = NULL;
    return n;
}

Deque *deque_create(void (*destroy)(element data)) {
    Deque *dq = (Deque *)malloc(sizeof(Deque));
    if(!dq) error("Malloc Failed Error");
    dq->size = 0;
    dq->front = dq->rear = NULL;
    dq->destroy = destroy;
    return dq;
}

int deque_size(Deque *dq) {
    return dq->size;
}

int deque_is_empty(Deque *dq) {
    return !dq->size;
}

void deque_add_front(Deque *dq, element data) {
    Node *n = create_node(data);
    if(dq->front) {
        dq->front->next = n;
        n->prev = dq->front;
    } else dq->rear = n;
    dq->front = n;
    dq->size++;
}

void deque_add_rear(Deque *dq, element data) {
    Node *n = create_node(data);
    if(dq->rear) {
        dq->rear->prev = n;
        n->next = dq->rear;
    } else dq->front = n;
    dq->rear = n;
    dq->size++;
}

element deque_delete_front(Deque *dq) {
    if(!dq->front) return NULL;
    Node *n = dq->front;
    element r = n->data;
    if((dq->front = n->prev)) n->prev->next = NULL;
    free(n);
    dq->size--;
    return r;
}

element deque_delete_rear(Deque *dq) {
    if(!dq->rear) return NULL;
    Node *n = dq->rear;
    element r = n->data;
    if((dq->rear = n->next)) n->next->prev = NULL;
    free(n);
    dq->size--;
    return r;
}

void deque_free(Deque *dq) {
    for(Node *n = dq->front, *t; n; n = t) {
        t = n->prev;
        if(dq->destroy) dq->destroy(n->data);
        free(n);
    }
}