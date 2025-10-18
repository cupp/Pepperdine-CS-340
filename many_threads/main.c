#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

volatile int n = 0;
pthread_mutex_t mutex; // not a binary semaphore!

void* routine() {
    for (int i = 0; i < 10000000; i++) {
        pthread_mutex_lock(&mutex);
        n++;
        pthread_mutex_unlock(&mutex);
    }
}

int main(int argc, char const *argv[])
{
    pthread_t t[8];
    int i;

    pthread_mutex_init(&mutex, NULL);
    for (i = 0; i < 8; i++) {
        if (pthread_create(t + i, NULL, &routine, NULL) != 0) {
            perror("Failed to create thread\n");
            return 1;
        }
    }
    for (i = 0; i < 8; i++) {
        if (pthread_join(t[i], NULL) != 0) {
            perror("Join failed.\n");
            return 2;
        }
    }
    pthread_mutex_destroy(&mutex);
    printf("n = %d\n", n);
    return 0;
}
