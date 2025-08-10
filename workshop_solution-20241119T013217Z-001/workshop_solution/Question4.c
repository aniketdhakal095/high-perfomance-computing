#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#define MAX 10000

typedef struct {
    int start;
    int end;
    int threadid;
} threaddata;

int total_prime_count = 0;  // Shared variable to track the total number of primes found
pthread_mutex_t lock;  // Mutex to protect access to total_prime_count

void *print_primes(void *p) {
    threaddata *range = (threaddata*)p;
    int i, c;

    for (i = range->start; i <= range->end; i++) {
        pthread_mutex_lock(&lock);  // Lock before checking or updating total_prime_count
        if (total_prime_count >= 5) {
            pthread_mutex_unlock(&lock);  // Unlock before exiting
            pthread_exit(NULL);  // Exit if 5 primes have already been found
        }
        pthread_mutex_unlock(&lock);

        for (c = 2; c <= i - 1; c++) {
            if (i % c == 0) {
                break;
            }
        }
        if (c == i && i > 1) {
            printf("Thread ID: %d, Prime number: %d\n", range->threadid, i);

            pthread_mutex_lock(&lock);
            total_prime_count++;
            if (total_prime_count >= 5) {
                pthread_mutex_unlock(&lock);
                pthread_exit(NULL);  // Exit immediately once the 5th prime is found
            }
            pthread_mutex_unlock(&lock);
        }
    }

    pthread_exit(NULL);
}

int main() {
    int noofthreads;
    printf("Enter the number of threads: ");
    scanf("%d", &noofthreads);

    if (noofthreads < 1) {
        printf("Number of threads should be at least 1.\n");
        return 1;
    }

    pthread_t threads[noofthreads];
    threaddata ranges[noofthreads];
    pthread_mutex_init(&lock, NULL);  // Initialize the mutex

    int range_size = MAX / noofthreads;
    int start = 1, i;

    // Create threads and assign ranges to each thread
    for (i = 0; i < noofthreads; i++) {
        ranges[i].start = start;
        if (i == noofthreads - 1) {
        ranges[i].end = MAX;  // Last thread takes any remaining numbers up to MAX
		} else {
        ranges[i].end = start + range_size - 1;
		}
        ranges[i].threadid = i + 1;
        start = ranges[i].end + 1;

        pthread_create(&threads[i], NULL, print_primes, &ranges[i]);
    }

    // Wait until the 5th prime number is found, then cancel all threads
    while (total_prime_count < 5) {
        // Main thread waits for the 5th prime number to be found
    }

    // After 5 primes are found, cancel all threads
    for (i = 0; i < noofthreads; i++) {
        pthread_cancel(threads[i]);
    }

    // Wait for all threads to finish
    for (i = 0; i < noofthreads; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);  // Clean up the mutex
    printf("Program terminated after finding 5 prime numbers.\n");

    return 0;
}

