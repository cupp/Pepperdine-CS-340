#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

void* roll_die() {
    int value = rand() % 6 + 1;  // random int between 1 and 6
    int *die_result = malloc(sizeof(int));
    *die_result = value;
    // printf("value = %d\n", value);
    printf("Thread result: %p\n", die_result);
    return (void*) die_result;
}

int main(int argc, char const *argv[])
{
    int *result;
    srand(time(NULL));
    rand(); rand(); rand();
    pthread_t th[5];
    int dice[5];
    for (int i = 0; i < 5; i++) {
        if (pthread_create(&th[i], NULL, &roll_die, NULL) != 0) {
            perror("Error creating thread\n");
            return 1;
        }
        if (pthread_join(th[i], (void**) &result) != 0) {
            perror("Error joining thread\n");
            return 2;
        }
    }
    printf("Main result = %p\n", result);
    printf("Die value = %d\n", *result);
    free(result);
    return 0;
}
