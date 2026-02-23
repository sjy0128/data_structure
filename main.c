#include <stdio.h>
#include "queue.h"

int main(void) {
    int a = 3, b = 1, c = 5;

    Queue *st = queue_create(NULL);
    Queue *st2 = queue_create(NULL);
    
    queue_enqueue(st, &a);
    queue_enqueue(st, &b);
    queue_enqueue(st, &c);

    queue_enqueue(st2, &b);
    queue_enqueue(st2, &b);
    queue_enqueue(st2, &a);
    queue_enqueue(st2, &b);
    queue_enqueue(st2, &c);
    queue_enqueue(st2, &a);

    while(!queue_is_empty(st)) printf("%d ", *(int*)queue_dequeue(st));
    printf("\n");
    while(!queue_is_empty(st2)) printf("%d ", *(int*)queue_dequeue(st2));
    printf("\n");

    queue_free(st);
    queue_free(st2);

    return 0;
}