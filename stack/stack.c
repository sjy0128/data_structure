#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

typedef struct Node {
    element data;
    struct Node *next;
} Node;

struct Stack {
    int size;
    Node *top;
    void (*destroy)(element data);
};

static Node *node_create(element data);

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

Stack *stack_create(void (*destroy)(element data)) {
    Stack *st = (Stack *)malloc(sizeof(Stack));
    if(!st) {
        printf("Malloc Failed\n");
        exit(1);
    }
    st->size = 0;
    st->top = NULL;
    st->destroy = destroy;
    return st;
}

int stack_size(const Stack *st) {
    return st->size;
}

int stack_is_empty(const Stack *st) {
    return !st->size;
}

void stack_push(Stack *st, element data) {
    Node *node = node_create(data);
    node->next = st->top;
    st->top = node;
    st->size++;
}

element stack_pop(Stack *st) {
    if(stack_is_empty(st)) return NULL;
    Node *node = st->top;
    element data = node->data;
    st->top = node->next;
    free(node);
    st->size--;
    return data;
}

void stack_free(Stack *st) {
    element temp;
    while(!stack_is_empty(st)) {
        temp = stack_pop(st);
        if(st->destroy) st->destroy(temp);
    }
    free(st);
}