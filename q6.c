#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_THREADS 100 
void *threadFunction(void *arg) {
    int threadNum = *((int *)arg); 
    for (int i = 0; i < 10; i++) {
        printf("Thread ID %ld: i=%d (Thread Number: %d)\n", pthread_self(), i, threadNum);
        usleep(1000);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <number_of_threads>\n", argv[0]);
        return 1; 
    }

    int numThreads = atoi(argv[1]); 
    if (numThreads < 1 || numThreads > MAX_THREADS) {
        printf("Please enter a number between 1 and %d.\n", MAX_THREADS);
        return 1; 
    }

    pthread_t *thrIDs = malloc(numThreads * sizeof(pthread_t)); 
    int *threadArgs = malloc(numThreads * sizeof(int)); 
    for (int i = 0; i < numThreads; i++) {
        threadArgs[i] = i + 1;
        pthread_create(&thrIDs[i], NULL, threadFunction, &threadArgs[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(thrIDs[i], NULL);
    }

    free(thrIDs); 
    free(threadArgs); 

    return 0;
}