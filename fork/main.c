#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char const *argv[])
{
    int pid = fork();
    if (pid != 0) {
        fork();
    }
    printf("Hello, world!\n");


    // if (pid == 0) {
    //     printf("Hello! I am the child!\n");
    // } else {
    //     printf("Hello! I am the parent!\n");
    // }
    return 0;
}
