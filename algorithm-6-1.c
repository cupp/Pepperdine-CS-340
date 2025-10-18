#include <stdio.h>
#include <stdlib.h>
#include "sem.h"

volatile int n = 0;
semaphore s;

void *pRun(void *x) {
    int i, temp;
    for (i = 0; i < 10000000; i++) {
        semaphore_wait(&s);
        temp = n;
        n = temp + 1;
        semaphore_signal(&s);
    }
    return NULL;
}

void *qRun(void *x) {
    int i, temp;
    for (i = 0; i < 10000000; i++) {
        semaphore_wait(&s);
        temp = n;
        n = temp + 1;
        semaphore_signal(&s);
    }
    return NULL;
}

int main() {
    pthread_t p, q;
    semaphore_init(&s, 1);
    pthread_create(&p, NULL, pRun, NULL);
    pthread_create(&q, NULL, qRun, NULL);
    pthread_join(p, NULL);
    pthread_join(q, NULL);
    printf("The value of n is %d.\n", n);
    return 0;
}