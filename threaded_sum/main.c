#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <pthread.h>

void timediff(struct timespec start, struct timespec end, struct timespec *diff) {
    diff->tv_sec = end.tv_sec - start.tv_sec;
    long int startNs = start.tv_nsec;
    long int endNs = end.tv_nsec;
    if (startNs > endNs && diff->tv_sec > 0) {
        diff->tv_sec--;
        endNs += 1000000000;
    }
    diff->tv_nsec = endNs - startNs;
}

int main(int argc, char const *argv[])
{
    const uint64_t n = 4000000000;
    uint64_t sum = 0;
    struct timespec start, end, elapsed;
    clock_gettime(CLOCK_REALTIME, &start);
    for (long int i = 1; i < n; i++) {
        sum += i;
    }
    clock_gettime(CLOCK_REALTIME, &end);
    timediff(start, end, &elapsed);
    printf("The sum from 1 to %lu = %lu\n", n, sum);
    printf("Elapsed time = %ld s %ld ns\n", elapsed.tv_sec, elapsed.tv_nsec);
    return 0;
}