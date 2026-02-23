#ifndef STACK_H
#define STACK_H

typedef void* element;

typedef struct Stack Stack;

Stack *stack_create(void (*destroy)(element data));

int stack_size(const Stack *st);

int stack_is_empty(const Stack *st);

void stack_push(Stack *st, element data);

element stack_pop(Stack *st);

void stack_free(Stack *st);

#endif