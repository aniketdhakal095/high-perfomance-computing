#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 10000 // Defining the upper limit for prime number generation

// Structure to hold the range and thread ID for each thread
typedef struct {
    int start;     // Starting number for this thread's range
    int end;       // Ending number for this thread's range
    int threadid;  // Unique ID for the thread
} threaddata;

// Function executed by each thread to find and print prime numbers
void *print_primes(void *p) {
    threaddata *range = (threaddata*)p; // Cast the argument to threaddata
    int i, c;
    // Iterate through the range to find prime numbers
    for (i = range->start; i <= range->end; i++) {
        // Check if the number is prime
        for (c = 2; c <= i - 1; c++) {
            if (i % c == 0) {
                break; // Not a prime number
            }
        }
        // If c equals i and i is greater than 1, it's a prime number
        if (c == i && i > 1) {
            printf("Threadid:%d Prime number: %d\n", range->threadid, i); // Print the prime number
        }
    }
    return NULL; // Exit the thread
}

int main() {
    int noofthreads; // Variable to store the number of threads
    printf("Enter the number of threads: ");
    scanf("%d", &noofthreads); // Get user input for number of threads

    // Validate the number of threads
    if (noofthreads < 1) {
        printf("Number of threads should be at least 1.\n");
        return 1; // Exit if the input is invalid
    }

    // Allocate memory for thread identifiers and thread data structures
    pthread_t *threads = malloc(noofthreads * sizeof(pthread_t));
    threaddata *ranges = malloc(noofthreads * sizeof(threaddata));

    int range_size = MAX / noofthreads; // Calculate the size of each thread's range
    int start = 1; // Starting point for the range
    int i;

    // Create threads and assign ranges
    for (i = 0; i < noofthreads; i++) {
        ranges[i].start = start; // Set the starting number for this thread
        if (i == noofthreads - 1) {
            ranges[i].end = MAX; // Last thread takes all remaining numbers up to MAX
        } else {
            ranges[i].end = start + range_size - 1; // Set the ending number for this thread
        }
        ranges[i].threadid = i + 1; // Assign a unique thread ID
        start = ranges[i].end + 1; // Update start for the next thread

        // Create a new thread
        pthread_create(&threads[i], NULL, print_primes, &ranges[i]);
    }

    // Wait for all threads to finish execution
    for (i = 0; i < noofthreads; i++) {
        pthread_join(threads[i], NULL); // Join each thread
    }

    // Free allocated memory
    free(threads);
    free(ranges);

    return 0; // Exit the program
}