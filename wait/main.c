#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

int main(int argc, char const *argv[])
{
    srand(time(0));
    rand(); rand(); rand();
    int pid = fork();
    int n;
    if (pid == 0) {
        n = 1;
    } else {
        n = 6;
    }
    if (pid != 0) {
        wait(NULL);
    }
    int i;
    for (i = n; i < n + 5; i++) {
        sleep(rand() % 2);
        printf("%d ", i);
        fflush(stdout);
    }
    if (pid != 0) {
        printf("\n");
    }
    return 0;
}
