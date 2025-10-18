#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

volatile int x = 2;


void* routine() {
    printf("Hello, world!\n");
    x++;
    return 0;
}

void* routine2() {
    printf("Hello, world!\n");
    return 0;
}

int main(int argc, char const *argv[])
{
    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, &routine, NULL) != 0) {
        return 1;
    }
    if (pthread_create(&t2, NULL, &routine2, NULL) != 0) {
        return 2;
    }
    if (pthread_join(t1, NULL) != 0) {
        return 3;
    }
    if (pthread_join(t2, NULL) != 0) {
        return 4;
    }
    printf("The value of x is %d\n", x);
    return 0;
}
