#ifndef DEQUE_H
#define DEQUE_H

typedef void* element;

typedef struct Deque Deque;

Deque *deque_create(void (*destroy)(element data));

int deque_size(Deque *dq);

int deque_is_empty(Deque *dq);

void deque_add_front(Deque *dq, element data);

void deque_add_rear(Deque *dq, element data);

element deque_delete_front(Deque *dq);

element deque_delete_rear(Deque *dq);

void deque_free(Deque *dq);

#endif