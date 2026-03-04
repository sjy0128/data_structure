#include <stdio.h>
#include "deque.h"

int vp2i(void *vp) {
    return *((int*)vp);
}

int main(void) {
    int a = 10, b = 20, c = 30;

    Deque *dq = deque_create(NULL);
    deque_add_front(dq, &a);
    deque_add_rear(dq, &b);
    deque_add_front(dq, &c);
    deque_add_front(dq, &a);
    deque_add_rear(dq, &b);
    deque_add_front(dq, &c);
    while(!deque_is_empty(dq)) {
        printf("%d\n", vp2i(deque_delete_rear(dq)));
        printf("%d\n", vp2i(deque_delete_front(dq)));
    }
    deque_free(dq);
    return 0;
}